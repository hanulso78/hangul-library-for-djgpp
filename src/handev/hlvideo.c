/*
 *      File HLVIDEO.C
 *      Display memory access and real mode helpers of the DJGPP port
 */


#include <dpmi.h>
#include <go32.h>
#include <sys/farptr.h>
#include <sys/movedata.h>
#include "hlvideo.h"


/** External variables *****************************************************/

extern byte _bank;       /* The current bank, kept for hgetbank()          */

hlvideo_t hl_video = {0, 0xa0000UL, 0, 1, 0, -1, 0, 0, 0};
volatile int _hldevbusy = 0;
void (*volatile _hlafterdraw)(void) = NULL;


/** Real mode memory and BIOS access ***************************************/

unsigned hl_peekb(unsigned seg, unsigned off)
{
    return _farpeekb(_dos_ds, seg * 16UL + off);
}

unsigned hl_peekw(unsigned seg, unsigned off)
{
    return _farpeekw(_dos_ds, seg * 16UL + off);
}

void hl_pokeb(unsigned seg, unsigned off, unsigned value)
{
    _farpokeb(_dos_ds, seg * 16UL + off, value);
}

void hl_pokew(unsigned seg, unsigned off, unsigned value)
{
    _farpokew(_dos_ds, seg * 16UL + off, value);
}

unsigned hl_int10(unsigned ax, unsigned bx, unsigned cx, unsigned dx)
{
    __dpmi_regs r;

    memset(&r, 0, sizeof(r));
    r.x.ax = ax;
    r.x.bx = bx;
    r.x.cx = cx;
    r.x.dx = dx;
    __dpmi_int(0x10, &r);
    return r.x.ax;
}

unsigned long hl_tbaddr(void)
{
    return __tb;
}

unsigned hl_tbseg(void)
{
    return __tb >> 4;
}

unsigned hl_tbsize(void)
{
    return _go32_info_block.size_of_transfer_buffer;
}


/** Mapping ****************************************************************/

static void freelfb(void)
{
    if (hl_video.lfbsel != 0) {
        __dpmi_meminfo mi;

        __dpmi_free_ldt_descriptor(hl_video.lfbsel);
        mi.address = hl_video.lfblinear;
        mi.size = hl_video.lfbsize;
        __dpmi_free_physical_address_mapping(&mi);
        hl_video.lfbsel = 0;
    }
}

void hl_video_setwindow(unsigned seg)
{
    freelfb();
    hl_video.sel = _dos_ds;
    hl_video.base = seg * 16UL;
    hl_video.banked = 0;
    hl_video.bankunits = 1;
    hl_video.dualwin = 0;
    hl_video.curbank = -1;
}

void hl_video_setbanked(unsigned seg, int bankunits, int dualwin)
{
    freelfb();
    hl_video.sel = _dos_ds;
    hl_video.base = seg * 16UL;
    hl_video.banked = 1;
    hl_video.bankunits = (bankunits > 0) ? bankunits : 1;
    hl_video.dualwin = dualwin;
    hl_video.curbank = -1;
}

int hl_video_setlfb(unsigned long physaddr, unsigned long size)
{
    __dpmi_meminfo mi;
    int sel;

    freelfb();
    size = (size + 0xfffUL) & ~0xfffUL;
    mi.address = physaddr;
    mi.size = size;
    if (__dpmi_physical_address_mapping(&mi) != 0) return ERROR;
    sel = __dpmi_allocate_ldt_descriptors(1);
    if (sel < 0) {
        __dpmi_free_physical_address_mapping(&mi);
        return ERROR;
    }
    if (__dpmi_set_segment_base_address(sel, mi.address) != 0 ||
        __dpmi_set_segment_limit(sel, size - 1) != 0) {
        __dpmi_free_ldt_descriptor(sel);
        __dpmi_free_physical_address_mapping(&mi);
        return ERROR;
    }
    hl_video.lfbsel = sel;
    hl_video.lfblinear = mi.address;
    hl_video.lfbsize = size;
    hl_video.sel = sel;
    hl_video.base = 0;
    hl_video.banked = 0;
    hl_video.bankunits = 1;
    hl_video.dualwin = 0;
    hl_video.curbank = -1;
    return NOERROR;
}

void hl_video_release(void)
{
    hl_video_setwindow(0xa000);
}


/** Bank switching *********************************************************/

void hl_setbank(int bank)
{
    __dpmi_regs r;

    hl_video.curbank = bank;
    _bank = (byte)bank;
    if (!hl_video.banked) return;

    memset(&r, 0, sizeof(r));
    r.x.ax = 0x4f05;
    r.x.bx = 0x0000;                       /* Window A */
    r.x.dx = bank * hl_video.bankunits;
    __dpmi_int(0x10, &r);
    if (hl_video.dualwin) {
        memset(&r, 0, sizeof(r));
        r.x.ax = 0x4f05;
        r.x.bx = 0x0001;                   /* Window B */
        r.x.dx = bank * hl_video.bankunits;
        __dpmi_int(0x10, &r);
    }
}


/** Block transfer *********************************************************/

void hl_vwrite(unsigned long off, const void *buf, unsigned n)
{
    if (n == 0) return;
    if (!hl_video.banked) {
        movedata(_my_ds(), (unsigned)buf, hl_video.sel,
                 hl_video.base + off, n);
        return;
    }
    while (n > 0) {
        unsigned chunk = 0x10000U - (unsigned)(off & 0xffffUL);

        if (chunk > n) chunk = n;
        movedata(_my_ds(), (unsigned)buf, hl_video.sel, hl_vaddr(off),
                 chunk);
        buf = (const char *)buf + chunk;
        off += chunk;
        n -= chunk;
    }
}

void hl_vread(unsigned long off, void *buf, unsigned n)
{
    if (n == 0) return;
    if (!hl_video.banked) {
        movedata(hl_video.sel, hl_video.base + off, _my_ds(),
                 (unsigned)buf, n);
        return;
    }
    while (n > 0) {
        unsigned chunk = 0x10000U - (unsigned)(off & 0xffffUL);

        if (chunk > n) chunk = n;
        movedata(hl_video.sel, hl_vaddr(off), _my_ds(), (unsigned)buf,
                 chunk);
        buf = (char *)buf + chunk;
        off += chunk;
        n -= chunk;
    }
}

void hl_vfill(unsigned long off, int value, unsigned n)
{
    char buf[256];

    memset(buf, value, (n < sizeof(buf)) ? n : sizeof(buf));
    while (n > 0) {
        unsigned chunk = (n < sizeof(buf)) ? n : sizeof(buf);

        hl_vwrite(off, buf, chunk);
        off += chunk;
        n -= chunk;
    }
}


/** Clock ******************************************************************/

/* BIOS timer ticks since midnight, 18.2 per second */

#undef clock

clock_t hl_clock(void)
{
    return (clock_t)_farpeekl(_dos_ds, 0x046cUL);
}
