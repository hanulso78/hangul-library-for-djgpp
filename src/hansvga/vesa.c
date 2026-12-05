/*
 *      File VESA.C
 *      Super VGA support of the DJGPP port: VESA BIOS Extension only
 *
 *      The original HANSVGA library drove some thirty Super VGA chip sets
 *      directly and used VESA as one more "chip".  Every card that can run
 *      a 32-bit DPMI program has a VESA BIOS, so this port keeps only the
 *      VESA information structure.  Video modes are found by their
 *      resolution and pixel format in the mode list of the BIOS instead of
 *      fixed mode numbers, and a linear frame buffer is used when the BIOS
 *      offers one (VBE 2.0 or later).
 */


#include <dpmi.h>
#include <go32.h>
#include <sys/farptr.h>
#include <sys/movedata.h>
#include "hanerror.h"
#include "hanmode.h"
#include "hansvga.h"
#include "hlvideo.h"


/** Macro constants ********************************************************/

#define MAXVBEMODES 256

#define MA_SUPPORTED 0x0001     /* Mode attributes */
#define MA_GRAPHICS  0x0010
#define MA_NOBANK    0x0040
#define MA_LFB       0x0080

#define MM_PLANAR 3             /* Memory models */
#define MM_PACKED 4
#define MM_DIRECT 6


/** Type definition ********************************************************/

typedef struct {
    word mode;
    word attributes;
    byte winAattr, winBattr;
    word granularity;           /* K bytes */
    word winsize;               /* K bytes */
    word winAseg, winBseg;
    word bpsl;
    word xres, yres;
    byte planes, bpp, memmodel;
    byte redsize, greensize, bluesize;
    unsigned long physbase;
} vbemode_t;


/** External variables *****************************************************/

extern int _bpsl;

void hl_settruecolorbytes(int bytes);   /* devpack.c */

svgainfo_t far *_svgainfolist = &_svgainfo_VESA;
svgainfo_t far *_cursvgainfo;   /* = NULL  */
bool _detectVESAonly = true;
bool _rwbank;                   /* = false */
byte _rbank, _wbank;
word _biosseg = 0xc000;

/* If true, use the linear frame buffer of VBE 2.0 or later when it is */
/* available.  Set it to false before the initialization to force the  */
/* 64K window with bank switching.  The default is true.               */

bool _usevesalfb = true;

/* Information on the mode that is set, for the curious */

word _vesamode;                 /* VBE mode number, 0 if none        */
bool _vesalfbactive;            /* The linear frame buffer is in use */


/** Static variables *******************************************************/

static bool vbedetected;
static word vbeversion;
static unsigned long vbememory; /* bytes */
static word vbemodes[MAXVBEMODES + 1];
static int vbemodecount;


/** VBE calls **************************************************************/

static bool vbe_getinfo(void)
{
    __dpmi_regs r;
    byte info[512];
    unsigned long listaddr;
    int i;

    if (vbedetected) return true;

    memset(info, 0, sizeof(info));
    memcpy(info, "VBE2", 4);    /* Ask for the VBE 2.0 information */
    dosmemput(info, sizeof(info), __tb);
    memset(&r, 0, sizeof(r));
    r.x.ax = 0x4f00;
    r.x.es = __tb >> 4;
    r.x.di = __tb & 0x0f;
    __dpmi_int(0x10, &r);
    if (r.x.ax != 0x004f) return false;
    dosmemget(__tb, sizeof(info), info);
    if (memcmp(info, "VESA", 4) != 0) return false;

    vbeversion = info[4] | (info[5] << 8);
    vbememory = (unsigned long)(info[0x12] | (info[0x13] << 8)) * 0x10000UL;

    /* The mode list may lie in the block itself: copy it before the */
    /* transfer buffer is used again                                 */

    listaddr = (unsigned long)(info[0x10] | (info[0x11] << 8)) * 16 +
               (info[0x0e] | (info[0x0f] << 8));
    vbemodecount = 0;
    for (i = 0; i < MAXVBEMODES; i++) {
        word mode = _farpeekw(_dos_ds, listaddr + i * 2);

        if (mode == 0xffff) break;
        vbemodes[vbemodecount++] = mode;
    }
    vbedetected = true;
    return true;
}

static bool vbe_getmodeinfo(word mode, vbemode_t *mi)
{
    __dpmi_regs r;
    byte buf[256];

    memset(buf, 0, sizeof(buf));
    dosmemput(buf, sizeof(buf), __tb);
    memset(&r, 0, sizeof(r));
    r.x.ax = 0x4f01;
    r.x.cx = mode;
    r.x.es = __tb >> 4;
    r.x.di = __tb & 0x0f;
    __dpmi_int(0x10, &r);
    if (r.x.ax != 0x004f) return false;
    dosmemget(__tb, sizeof(buf), buf);

    mi->mode = mode;
    mi->attributes = buf[0x00] | (buf[0x01] << 8);
    mi->winAattr = buf[0x02];
    mi->winBattr = buf[0x03];
    mi->granularity = buf[0x04] | (buf[0x05] << 8);
    mi->winsize = buf[0x06] | (buf[0x07] << 8);
    mi->winAseg = buf[0x08] | (buf[0x09] << 8);
    mi->winBseg = buf[0x0a] | (buf[0x0b] << 8);
    mi->bpsl = buf[0x10] | (buf[0x11] << 8);
    mi->xres = buf[0x12] | (buf[0x13] << 8);
    mi->yres = buf[0x14] | (buf[0x15] << 8);
    mi->planes = buf[0x18];
    mi->bpp = buf[0x19];
    mi->memmodel = buf[0x1b];
    mi->redsize = buf[0x1f];
    mi->greensize = buf[0x21];
    mi->bluesize = buf[0x23];
    mi->physbase = buf[0x28] | (buf[0x29] << 8) |
                   ((unsigned long)buf[0x2a] << 16) |
                   ((unsigned long)buf[0x2b] << 24);
    return true;
}


/** Mode search ************************************************************/

static const int xres[] = {640, 800, 1024, 1280, 1600};
static const int yres[] = {480, 600, 768, 1024, 1200};

/* The pixel format and the resolution of a Hangul mode */

void far svga_getbppres(int hanmode, int far *bpp, int far *res)
{
    *bpp = *res = RESNONE;
    if (hanmode >= HANSVGA640X400HI && hanmode <= HANSVGA1280HI) {
        static const signed char r[] = {0, 0, 1, 1, 2, 2, 3, 3};
        static const signed char b[] = {BPP8, BPP8, BPP4, BPP8, BPP4, BPP8,
                                        BPP4, BPP8};

        *res = r[hanmode - HANSVGA640X400HI];
        *bpp = b[hanmode - HANSVGA640X400HI];
    } else if (hanmode >= HANHICOL640LO && hanmode <= HANHICOL1280HI) {
        *res = (hanmode - HANHICOL640LO) / 2;
        *bpp = ((hanmode - HANHICOL640LO) & 1) ? BPP16 : BPP15;
    } else if (hanmode >= HANTRUE640LO && hanmode <= HANTRUE1280HI) {
        *res = (hanmode - HANTRUE640LO) / 2;
        *bpp = ((hanmode - HANTRUE640LO) & 1) ? BPP32 : BPP24;
    }
}

static bool matchmode(const vbemode_t *mi, int width, int height, int bpp)
{
    if ((mi->attributes & (MA_SUPPORTED | MA_GRAPHICS)) !=
        (MA_SUPPORTED | MA_GRAPHICS)) return false;
    if (mi->xres != width || mi->yres != height) return false;
    switch (bpp) {
    case BPP4:
        return (mi->bpp == 4 && mi->memmodel == MM_PLANAR);
    case BPP8:
        return (mi->bpp == 8 && mi->memmodel == MM_PACKED);
    case BPP15:
        return (mi->bpp == 15 || (mi->bpp == 16 && mi->greensize == 5));
    case BPP16:
        return (mi->bpp == 16 && mi->greensize != 5);
    case BPP24:
        return (mi->bpp == 24);
    case BPP32:
        return (mi->bpp == 32);
    }
    return false;
}

/* Find the VBE mode of a Hangul mode; returns false if there is none */

static bool findmode(int hanmode, vbemode_t *mi)
{
    /* The mode numbers of the VBE 1.2 standard, tried when the BIOS */
    /* does not list a mode                                          */

    static const word stdmodes[] = {
        0x100, 0x101, 0x102, 0x103, 0x104, 0x105, 0x106, 0x107,
        0x110, 0x111, 0x112, 0x113, 0x114, 0x115, 0x116, 0x117,
        0x118, 0x119, 0x11a, 0x11b, 0
    };
    int bpp, res, width, height, i;

    if (!vbe_getinfo()) return false;
    svga_getbppres(hanmode, &bpp, &res);
    if (res == RESNONE) return false;
    width = xres[res];
    height = (hanmode == HANSVGA640X400HI) ? 400 : yres[res];

    for (;;) {
        for (i = 0; i < vbemodecount; i++)
            if (vbe_getmodeinfo(vbemodes[i], mi) &&
                matchmode(mi, width, height, bpp)) return true;
        for (i = 0; stdmodes[i] != 0; i++)
            if (vbe_getmodeinfo(stdmodes[i], mi) &&
                matchmode(mi, width, height, bpp)) return true;

        /* 16M colors: take the other pixel size if the card has only */
        /* one of them (the device drivers adapt, see devpack.c)       */

        if (bpp == BPP24 && hanmode % 2 == 0) bpp = BPP32;
        else if (bpp == BPP32 && hanmode % 2 == 1) bpp = BPP24;
        else return false;
    }
}


/** The members of the SVGA information ************************************/

static bool far vesa_detect(void)
{
    return vbe_getinfo();
}

static word far vesa_getmodenum(int hanmode)
{
    vbemode_t mi;

    return findmode(hanmode, &mi) ? mi.mode : 0;
}

static bool far vesa_checkmemsize(int hanmode)
{
    vbemode_t mi;
    unsigned long need;

    if (!findmode(hanmode, &mi)) return false;
    need = (unsigned long)mi.bpsl * mi.yres;
    if (mi.memmodel == MM_PLANAR) need *= 4;
    return (vbememory == 0 || need <= vbememory);
}

static int far vesa_setmode(int hanmode)
{
    __dpmi_regs r;
    vbemode_t mi;
    bool lfb;

    if (!findmode(hanmode, &mi)) return ERROR;

    lfb = _usevesalfb && vbeversion >= 0x0200 && mi.memmodel != MM_PLANAR &&
          (mi.attributes & MA_LFB) && mi.physbase != 0;
    if (!lfb && (mi.attributes & MA_NOBANK)) return ERROR;

    for (;;) {
        memset(&r, 0, sizeof(r));
        r.x.ax = 0x4f02;
        r.x.bx = mi.mode | (lfb ? 0x4000 : 0);
        __dpmi_int(0x10, &r);
        if (r.x.ax == 0x004f) {
            if (!lfb) break;
            if (hl_video_setlfb(mi.physbase,
                                vbememory ? vbememory
                                : (unsigned long)mi.bpsl * mi.yres)
                == NOERROR) break;
        }
        /* The linear frame buffer failed: fall back to the window */
        if (!lfb || (mi.attributes & MA_NOBANK)) return ERROR;
        lfb = false;
    }

    if (!lfb) {
        int units = (mi.granularity > 0) ? 64 / mi.granularity : 1;
        bool dual = (mi.winBattr & 0x01) && mi.winBseg == mi.winAseg &&
                    (mi.winAattr & 0x07) != 0x07;

        if (units < 1) units = 1;
        hl_video_setbanked(mi.winAseg ? mi.winAseg : 0xa000, units, dual);
    }
    _bpsl = mi.bpsl;
    if (mi.bpp >= 24) hl_settruecolorbytes(mi.bpp / 8);
    _vesamode = mi.mode;
    _vesalfbactive = lfb;
    return NOERROR;
}

static void far vesa_resetmode(void)
{
    hl_video_release();
    _vesamode = 0;
    _vesalfbactive = false;
}

svgainfo_t _svgainfo_VESA = {
    SVGA_VESA, SVGACHIP_VESA, 0, false,
    vesa_detect, vesa_getmodenum, vesa_checkmemsize, vesa_setmode,
    NULL, NULL, NULL, vesa_resetmode, NULL
};


/** Detection **************************************************************/

void far svga_addlist(svgainfo_t far *svgainfo)
{
    svgainfo_t *p;

    for (p = _svgainfolist; p != NULL; p = p->nextinfo)
        if (p == svgainfo) return;
    svgainfo->nextinfo = _svgainfolist;
    _svgainfolist = svgainfo;
}

svgainfo_t far *far _detectsvga(void)
{
    svgainfo_t *p;

    for (p = _svgainfolist; p != NULL; p = p->nextinfo)
        if (p->detectsvga != NULL && p->detectsvga()) {
            if (p == &_svgainfo_VESA) p->memsize = vbememory / 1024;
            return p;
        }
    return NULL;
}
