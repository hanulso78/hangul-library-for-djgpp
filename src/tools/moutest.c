/*
 *      File MOUTEST.C
 *      Test of the interrupt driven mouse (developer aid, not part of the
 *      library)
 *
 *      A mouse cannot be moved in an unattended DOSBox, so a small real
 *      mode routine on the timer tick (INT 1Ch) calls the event handler
 *      the program gave to the mouse driver, as the driver does when the
 *      mouse moves.  Meanwhile the main program draws without calling
 *      hl_idle().  The cursor must follow, and no trace of it may be left
 *      on the screen.
 *
 *      usage: moutest [256]      (640x480 16 colors, or 320x200 256 colors)
 *      The result is written to the standard output.
 */


#include <stdio.h>
#include <string.h>
#include <dpmi.h>
#include <go32.h>
#include <sys/farptr.h>
#include <sys/movedata.h>
#include "hanlib.h"
#include "hanmou.h"

/* The real mode routine.  Data: +0 handler (offset, segment), +4 x, +6 y, */
/* +8 old INT 1Ch vector, +12 step x, +14 step y.  Code from +16.          */

static const unsigned char stub[] = {
    0x50, 0x53, 0x51, 0x52, 0x56, 0x57, 0x55, 0x1e, 0x06,  /* push all    */
    0x2e, 0xa1, 0x0c, 0x00,                    /* mov ax,cs:[12]          */
    0x2e, 0x01, 0x06, 0x04, 0x00,              /* add cs:[4],ax           */
    0x2e, 0xa1, 0x0e, 0x00,                    /* mov ax,cs:[14]          */
    0x2e, 0x01, 0x06, 0x06, 0x00,              /* add cs:[6],ax           */
    0x2e, 0x81, 0x26, 0x04, 0x00, 0xff, 0x01,  /* and word cs:[4],01ffh   */
    0x2e, 0x81, 0x26, 0x06, 0x00, 0xff, 0x00,  /* and word cs:[6],00ffh   */
    0xb8, 0x01, 0x00,                          /* mov ax,1 (moved)        */
    0x31, 0xdb,                                /* xor bx,bx               */
    0x2e, 0x8b, 0x0e, 0x04, 0x00,              /* mov cx,cs:[4]           */
    0x2e, 0x8b, 0x16, 0x06, 0x00,              /* mov dx,cs:[6]           */
    0x2e, 0xff, 0x1e, 0x00, 0x00,              /* call far cs:[0]         */
    0x07, 0x1f, 0x5d, 0x5f, 0x5e, 0x5a, 0x59, 0x5b, 0x58,  /* pop all     */
    0x2e, 0xff, 0x2e, 0x08, 0x00               /* jmp far cs:[8]          */
};

static int stubseg, stubsel;
static __dpmi_raddr old1c;
static void (*chain)(void);
static volatile long idlecalls;

static void countidle(void)
{
    idlecalls++;
    if (chain != NULL) chain();
}

static long ticks(void)
{
    return _farpeekl(_dos_ds, 0x46c);
}

static int starttimer(int stepx, int stepy)
{
    __dpmi_regs r;
    unsigned char data[16];
    __dpmi_raddr v;
    unsigned handoff, handseg;

    /* Swap the handler with nothing to learn its address, then put it back */

    memset(&r, 0, sizeof(r));
    r.x.ax = 0x14;
    __dpmi_int(0x33, &r);
    handoff = r.x.dx, handseg = r.x.es;
    {
        unsigned mask = r.x.cx;

        memset(&r, 0, sizeof(r));
        r.x.ax = 0x14;
        r.x.cx = mask;
        r.x.es = handseg;
        r.x.dx = handoff;
        __dpmi_int(0x33, &r);
    }
    if (handseg == 0) return -1;

    stubseg = __dpmi_allocate_dos_memory(8, &stubsel);
    if (stubseg == -1) return -1;
    __dpmi_get_real_mode_interrupt_vector(0x1c, &old1c);
    memset(data, 0, sizeof(data));
    data[0] = handoff & 255, data[1] = handoff >> 8;
    data[2] = handseg & 255, data[3] = handseg >> 8;
    data[4] = 40, data[6] = 40;
    data[8] = old1c.offset16 & 255, data[9] = old1c.offset16 >> 8;
    data[10] = old1c.segment & 255, data[11] = old1c.segment >> 8;
    data[12] = stepx, data[14] = stepy;
    dosmemput(data, 16, stubseg * 16);
    dosmemput(stub, sizeof(stub), stubseg * 16 + 16);
    v.segment = stubseg;
    v.offset16 = 16;
    __dpmi_set_real_mode_interrupt_vector(0x1c, &v);
    return 0;
}

static void stoptimer(void)
{
    __dpmi_set_real_mode_interrupt_vector(0x1c, &old1c);
    __dpmi_free_dos_memory(stubsel);
}

int main(int argc, char *argv[])
{
    bool hi = (argc > 1 && strcmp(argv[1], "256") == 0);
    int moves = 0, lastx, lasty, loops = 0, bad = 0, px, py, c;
    int x1, y1, x2, y2, color;
    long t0, idleduring;

    if (hi) inithanlib(STDMODE, HANVGA320HI, DEFHANFONT, DEFENGFONT);
    else inithanlib(STDMODE, HANVGA, DEFHANFONT, DEFENGFONT);
    if (mou_init(hi ? MOU_ARROW256 : MOU_ARROW16) < 0) {
        closehan();
        printf("FAIL mou_init\n");
        return 1;
    }
    mou_show();

    /* The drawing area, half of the screen; the cursor runs all over */

    x1 = hgetmaxapx() / 4, y1 = hgetmaxapy() / 4;
    x2 = hgetmaxapx() / 2, y2 = hgetmaxapy() / 2;

    chain = hl_idlehook;
    hl_idlehook = countidle;

    if (starttimer(hi ? 5 : 11, hi ? 3 : 7) < 0) {
        closehan();
        printf("FAIL no mouse handler\n");
        return 1;
    }

    idlecalls = 0;
    lastx = _moucurapx, lasty = _moucurapy;
    t0 = ticks();
    color = 0;
    while (ticks() - t0 < 55) {  /* About 3 seconds */
        color = 1 + loops % 6;
        hsolidbarpxy(x1, y1, x2, y2, color);
        hhline(x1, y1 + 2, x2 - x1 + 1, 15);
        loops++;
        if (_moucurapx != lastx || _moucurapy != lasty) {
            moves++;
            lastx = _moucurapx, lasty = _moucurapy;
        }
    }
    idleduring = idlecalls;
    stoptimer();
    hl_idlehook = chain;

    /* No trace of the cursor may be left */

    mou_hide();
    for (py = 0; py <= hgetmaxapy(); py++)
        for (px = 0; px <= hgetmaxapx(); px++) {
            c = hgetpixel(px, py);
            if (px >= x1 && px <= x2 && py >= y1 && py <= y2)
                c = (c != ((py == y1 + 2) ? 15 : color));
            else c = (c != 0);
            if (c) bad++;
        }
    mou_show();
    hgotoxy(1, 1);
    hprintf("moves %d loops %d idle %ld bad %d", moves, loops, idleduring,
            bad);
    hgetch();
    closehan();

    printf("%s: moves %d loops %d idle %ld bad %d\n",
           (moves >= 20 && idleduring == 0 && bad == 0) ? "PASS" : "FAIL",
           moves, loops, idleduring, bad);
    return 0;
}
