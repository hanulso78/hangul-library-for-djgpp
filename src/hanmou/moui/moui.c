/*
 *      File MOUI.C
 *      Low level mouse interface (INT 33h)
 *
 *      DJGPP port of HANMOU\MOUI\MI*.C (one file per mouse function in
 *      the original).
 *
 *      Event handlers.  The real mode mouse driver calls a 32-bit program
 *      through a DPMI real mode callback (function 0Ch is given the real
 *      mode address of the callback).  The callback puts the event in a
 *      queue and calls the handler at once, unless a device driver
 *      function of the library is drawing (_hldevbusy), the mouse is
 *      frozen, or the handler is already running.  Events left in the
 *      queue are handled by the next mouse interrupt or by hl_idle(),
 *      which the library calls whenever it reads the keyboard or the
 *      state of the mouse.  So the mouse cursor moves by itself, as it did
 *      in the original.
 *
 *      All the memory of the program is locked when the callback is
 *      installed, because a page fault cannot be served in an interrupt.
 *
 *      If _mouipolling is true when the handler is installed, or the
 *      callback cannot be allocated, the driver is polled instead:
 *      moui_poll() asks the driver what happened since the last call and
 *      calls the handler from hl_idle().
 */


#include <crt0.h>
#include <dos.h>
#include <dpmi.h>
#include <go32.h>
#include <unistd.h>
#include "moui.h"
#include "hlvideo.h"

#define mouint(r) __dpmi_int(MOUINT, &(r))


/** External variables *****************************************************/

/*const*/ bool _mouiactive = false;
/*const*/ int _mouihiddenlevel = -1;
/*const*/ int _mouibtnnum = 0;
/*const*/ word _mouiversion = 0x0000;

void (*_mouioldvector)();

/*const*/ bool _evnhandlerinstalled = false;
/*const*/ bool _altevnhandlerinstalled = false;


/** Static variables *******************************************************/

typedef void (*handler_t)(unsigned evn, unsigned btnstat, unsigned px,
                          unsigned py);

static word evnmask = EVN_NONE;
static handler_t evnhandler = NULL;
static word altevnmask = EVN_NONE;
static evnhand_t altevnhandler = NULL;

static int lastpx, lastpy;
static void (*lastidlehook)(void);

static __dpmi_regs r;

#define clearregs() memset(&r, 0, sizeof(r))

bool _mouipolling = false;

extern /*const*/ int _moufrozenlevel;  /* Defined in hanout\sys\houtvar.c */


/** Interrupt driven event handler *****************************************/

#define QUESIZE 64

typedef struct {
    word evn, btn;
    int px, py;
} queevn_t;

static volatile queevn_t que[QUESIZE];
static volatile int quehead, quetail;  /* Get at quehead, put at quetail */
static volatile int inhandler;

static bool usecallback;
static _go32_dpmi_seginfo cbinfo;
static __dpmi_regs cbregs;

/* Put an event in the queue.  Called with the interrupts disabled. */

static void putevn(word evn, word btn, int px, int py)
{
    int last = (quetail + QUESIZE - 1) % QUESIZE;
    int next = (quetail + 1) % QUESIZE;

    /* A move after a move that is still waiting replaces it */

    if (evn == EVN_MOVE && quehead != quetail && que[last].evn == EVN_MOVE) {
        que[last].btn = btn, que[last].px = px, que[last].py = py;
        return;
    }
    if (next == quehead) {
        /* Full: keep the newest position in the last event */
        que[last].btn = btn, que[last].px = px, que[last].py = py;
        return;
    }
    que[quetail].evn = evn, que[quetail].btn = btn;
    que[quetail].px = px, que[quetail].py = py;
    quetail = next;
}

/* Call the handler for the events in the queue */

static void drainque(void)
{
    queevn_t e;
    int was;

    was = disable();
    if (inhandler || evnhandler == NULL) {
        if (was) enable();
        return;
    }
    inhandler = 1;
    for (; ; ) {
        if (quehead == quetail) break;
        e.evn = que[quehead].evn, e.btn = que[quehead].btn;
        e.px = que[quehead].px, e.py = que[quehead].py;
        quehead = (quehead + 1) % QUESIZE;
        if (was) enable();
        evnhandler(e.evn, e.btn, e.px, e.py);
        was = disable() || was;
    }
    inhandler = 0;
    if (was) enable();
}

/* The real mode callback, entered from the mouse driver */
/* AX = condition mask, BX = buttons, CX = x, DX = y     */

static void callback(__dpmi_regs *rr)
{
    word evn = rr->x.ax & evnmask;

    if (evn == EVN_NONE || evnhandler == NULL) return;
    putevn(evn, rr->x.bx & BTN_ALL, (short)rr->x.cx, (short)rr->x.dx);
    if (_hldevbusy == 0 && _moufrozenlevel == 0) drainque();
}
static void callback_end(void) { }

/* Called by the device drivers when they end */

static void afterdraw(void)
{
    if (quehead != quetail && _moufrozenlevel == 0) drainque();
}

/* Lock all the memory of the program */

static void lockall(void)
{
    static bool locked;
    unsigned long top;

    if (locked) return;
    locked = true;
    _crt0_startup_flags |= _CRT0_FLAG_LOCK_MEMORY;  /* For later sbrk() */
    top = (unsigned long)sbrk(0);
    if (top > 0x1000) _go32_dpmi_lock_data((void *)0x1000, top - 0x1000);
    _go32_dpmi_lock_code((void *)callback,
                         (char *)callback_end - (char *)callback);
}

static bool installcallback(void)
{
    if (_mouipolling) return false;
    lockall();
    cbinfo.pm_offset = (unsigned long)callback;
    if (_go32_dpmi_allocate_real_mode_callback_retf(&cbinfo, &cbregs) != 0)
        return false;
    quehead = quetail = 0;
    inhandler = 0;
    clearregs();
    r.x.ax = 0x0c;
    r.x.cx = EVN_ALL;
    r.x.es = cbinfo.rm_segment;
    r.x.dx = cbinfo.rm_offset;
    mouint(r);
    _hlafterdraw = afterdraw;
    return true;
}

static void uninstallcallback(void)
{
    if (_hlafterdraw == afterdraw) _hlafterdraw = NULL;
    clearregs();
    r.x.ax = 0x0c;
    r.x.cx = 0;
    r.x.es = cbinfo.rm_segment;
    r.x.dx = cbinfo.rm_offset;
    mouint(r);
    _go32_dpmi_free_real_mode_callback(&cbinfo);
    quehead = quetail = 0;
}


/** Polled event handler ***************************************************/

/* Ask for the press (fn = 5) or release (fn = 6) count of a button */

static int btncount(int fn, int btn, int *px, int *py)
{
    clearregs();
    r.x.ax = fn;
    r.x.bx = btn;
    mouint(r);
    *px = (short)r.x.cx;
    *py = (short)r.x.dx;
    return r.x.bx;
}

void moui_poll(void)
{
    static bool inpoll;
    static const word downevn[2] = {EVN_LDOWN, EVN_RDOWN};
    static const word upevn[2] = {EVN_LUP, EVN_RUP};
    int btn, px, py, bpx, bpy, i;

    if (!_mouiactive || !_evnhandlerinstalled || evnhandler == NULL) return;
    if (usecallback) {
        drainque();
        return;
    }
    if (inpoll) return;
    inpoll = true;

    clearregs();
    r.x.ax = 0x03;
    mouint(r);
    btn = r.x.bx & BTN_ALL;
    px = (short)r.x.cx;
    py = (short)r.x.dx;

    if (px != lastpx || py != lastpy) {
        lastpx = px, lastpy = py;
        if (evnmask & EVN_MOVE) evnhandler(EVN_MOVE, btn, px, py);
    }

    /* Presses and releases are counted by the driver, so that a click */
    /* that began and ended between two polls is not lost              */

    for (i = 0; i < 2; i++) {
        int bit = 1 << i;
        int dpx, dpy, upx, upy;
        int downs = btncount(0x05, i, &dpx, &dpy);
        int ups = btncount(0x06, i, &upx, &upy);
        bool down = (downs > 0 && (evnmask & downevn[i]));
        bool up = (ups > 0 && (evnmask & upevn[i]));

        if (btn & bit) {
            /* The button is down now: a release, if any, came first */
            if (up) evnhandler(upevn[i], btn & ~bit, upx, upy);
            if (down) evnhandler(downevn[i], btn, dpx, dpy);
        } else {
            if (down) evnhandler(downevn[i], btn | bit, dpx, dpy);
            if (up) evnhandler(upevn[i], btn, upx, upy);
        }
    }
    (void)bpx, (void)bpy;
    inpoll = false;
}


/* The idle hook: poll the mouse after the hook that was there before */

static void idle(void)
{
    if (lastidlehook != NULL) lastidlehook();
    moui_poll();
}


/** Mouse functions ********************************************************/

/* Mouse function call No.0: Mouse Reset And Status */

int moui_init(void)
{
    *(bool *)&_mouiactive = false;
    if (hl_peekw(0x0000, MOUINT * 4) == 0 &&
        hl_peekw(0x0000, MOUINT * 4 + 2) == 0) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x00;
    mouint(r);
    if (r.x.ax != 0xffff) return MOUI_ERROR;
    *(int *)&_mouibtnnum = r.x.bx;
    *(bool *)&_mouiactive = true;
    *(int *)&_mouihiddenlevel = -1;
    clearregs();
    r.x.ax = 0x24;
    mouint(r);
    *(word *)&_mouiversion = r.x.bx;
    return _mouibtnnum;
}

void moui_close(void)
{
    if (!_mouiactive) return;
    moui_uninstallevnhandler();
    clearregs();
    r.x.ax = 0x00;
    mouint(r);
    *(bool *)&_mouiactive = false;
    *(int *)&_mouihiddenlevel = -1;
    *(int *)&_mouibtnnum = 0;
}

/* Mouse function call No.1: Show Cursor */

void moui_show(void)
{
    if (!_mouiactive) return;
    if (_mouihiddenlevel < 0) (*(int *)&_mouihiddenlevel)++;
    clearregs();
    r.x.ax = 0x01;
    mouint(r);
}

/* Mouse function call No.2: Hide Cursor */

void moui_hide(void)
{
    if (!_mouiactive) return;
    (*(int *)&_mouihiddenlevel)--;
    clearregs();
    r.x.ax = 0x02;
    mouint(r);
}

/* Mouse function call No.3: Get Button Status & Mouse Position */

void moui_getbtnpxy(int *btn, int *px, int *py)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x03;
    mouint(r);
    *btn = r.x.bx;
    *px = (short)r.x.cx;
    *py = (short)r.x.dx;
}

byte moui_getbtn(void)
{
    if (!_mouiactive) return BTN_NONE;
    clearregs();
    r.x.ax = 0x03;
    mouint(r);
    return r.x.bx;
}

int moui_getpx(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x03;
    mouint(r);
    return (short)r.x.cx;
}

int moui_getpy(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x03;
    mouint(r);
    return (short)r.x.dx;
}

/* Mouse function call No.4: Set Mouse Cursor Position */

void moui_moveto(int px, int py)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x04;
    r.x.cx = px;
    r.x.dx = py;
    mouint(r);
}

/* Mouse function call No.5: Get Button Press Information */

void moui_getbtnpressinfo(byte btn, byte *status, int *times,
                          int *lastx, int *lasty)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x05;
    r.x.bx = btn;
    mouint(r);
    *status = r.x.ax;
    *times = r.x.bx;
    *lastx = (short)r.x.cx;
    *lasty = (short)r.x.dx;
}

void moui_getpxylastpress(byte btn, int *lastx, int *lasty)
{
    byte status;
    int times;

    moui_getbtnpressinfo(btn, &status, &times, lastx, lasty);
}

/* Mouse function call No.6: Get Button Release Information */

void moui_getbtnreleaseinfo(byte btn, byte *status, int *times,
                            int *lastx, int *lasty)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x06;
    r.x.bx = btn;
    mouint(r);
    *status = r.x.ax;
    *times = r.x.bx;
    *lastx = (short)r.x.cx;
    *lasty = (short)r.x.dx;
}

void moui_getpxylastrelease(int btn, int *lastx, int *lasty)
{
    byte status;
    int times;

    moui_getbtnreleaseinfo(btn, &status, &times, lastx, lasty);
}

/* Mouse function call No.7:                          */
/* Set Minimum And Maximum Horizontal Cursor Position */
/* Mouse function call No.8:                          */
/* Set Minimum And Maximum Vertical Cursor Position   */

void moui_setwindow(int px1, int py1, int px2, int py2)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x07;
    r.x.cx = px1;
    r.x.dx = px2;
    mouint(r);
    clearregs();
    r.x.ax = 0x08;
    r.x.cx = py1;
    r.x.dx = py2;
    mouint(r);
}

/* Mouse function call No.9: Set Graphics Cursor Block */

void moui_setgraphmouse(int hotspotx, int hotspoty, word *shape)
{
    if (!_mouiactive) return;
    dosmemput(shape, 64, hl_tbaddr());
    clearregs();
    r.x.ax = 0x09;
    r.x.bx = hotspotx;
    r.x.cx = hotspoty;
    r.x.es = hl_tbseg();
    r.x.dx = hl_tbaddr() & 0x0f;
    mouint(r);
}

/* Mouse function call No.10: Set Text Cursor */

void moui_settextmouse(int type, word screenmask, word cursormask)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x0a;
    r.x.bx = type;
    r.x.cx = screenmask;
    r.x.dx = cursormask;
    mouint(r);
}

/* Mouse function call No.11: Read Mouse Motion Counters */

void moui_getmickey(int *mickeyx, int *mickeyy)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x0b;
    mouint(r);
    *mickeyx = (short)r.x.cx;
    *mickeyy = (short)r.x.dx;
}

/* Mouse function call No.13: Light Pen Emulation Mode On  */
/* Mouse function call No.14: Light Pen Emulation Mode Off */

void moui_lightpenemul(bool on)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = on ? 0x0d : 0x0e;
    mouint(r);
}

/* Mouse function call No.15: Set Mickey/Pixel Ratio */

void moui_setspeed(int xspeed, int yspeed)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x0f;
    r.x.cx = xspeed;
    r.x.dx = yspeed;
    mouint(r);
}

/* Mouse function call No.16: Conditional Off */

void moui_hideregion(int px1, int py1, int px2, int py2)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x10;
    r.x.cx = px1;
    r.x.dx = py1;
    r.x.si = px2;
    r.x.di = py2;
    mouint(r);
}

/* Mouse function call No.20: Swap Interrupt Subroutines */
/* (see the note at the top of this file)                */

void moui_installevnhandler(word evn, evnhand_t handler)
{
    if (!_mouiactive || _evnhandlerinstalled) return;

    /* Start from the present state: no event for what happened before */

    {
        int x, y;

        btncount(0x05, 0, &x, &y);
        btncount(0x06, 0, &x, &y);
        btncount(0x05, 1, &x, &y);
        btncount(0x06, 1, &x, &y);
    }
    clearregs();
    r.x.ax = 0x03;
    mouint(r);
    lastpx = (short)r.x.cx;
    lastpy = (short)r.x.dx;

    evnmask = evn;
    evnhandler = (handler_t)handler;
    usecallback = installcallback();
    lastidlehook = hl_idlehook;
    hl_idlehook = idle;
    *(bool *)&_evnhandlerinstalled = true;
}

void moui_uninstallevnhandler(void)
{
    if (!_mouiactive || !_evnhandlerinstalled) return;
    if (usecallback) {
        uninstallcallback();
        usecallback = false;
    }
    if (hl_idlehook == idle) hl_idlehook = lastidlehook;
    evnmask = EVN_NONE;
    evnhandler = NULL;
    *(bool *)&_evnhandlerinstalled = false;
}

/* Mouse function call No.21: Get Mouse Driver State Storage Requirements */

int moui_getstatbufsize(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x15;
    mouint(r);
    return r.x.bx;
}

/* Mouse function call No.22: Save Mouse Driver State */

void moui_savestat(void *statbuf)
{
    int size = moui_getstatbufsize();

    if (size <= 0 || (unsigned)size > hl_tbsize()) return;
    clearregs();
    r.x.ax = 0x16;
    r.x.bx = size;
    r.x.es = hl_tbseg();
    r.x.dx = hl_tbaddr() & 0x0f;
    mouint(r);
    dosmemget(hl_tbaddr(), size, statbuf);
}

/* Mouse function call No.23: Restore Mouse Driver State */

void moui_restorestat(const void *statbuf)
{
    int size = moui_getstatbufsize();

    if (size <= 0 || (unsigned)size > hl_tbsize()) return;
    dosmemput(statbuf, size, hl_tbaddr());
    clearregs();
    r.x.ax = 0x17;
    r.x.bx = size;
    r.x.es = hl_tbseg();
    r.x.dx = hl_tbaddr() & 0x0f;
    mouint(r);
}

/* Mouse function call No.24: Set Alternate Subroutine Call Mask And Address */
/* The alternate handlers are remembered but never called in this port.      */

void moui_installaltevnhandler(word evn, evnhand_t handler)
{
    if (!_mouiactive || _altevnhandlerinstalled) return;
    altevnmask = evn;
    altevnhandler = handler;
    *(bool *)&_altevnhandlerinstalled = true;
}

void moui_uninstallaltevnhandler(void)
{
    if (!_mouiactive || !_altevnhandlerinstalled) return;
    altevnmask = EVN_NONE;
    altevnhandler = NULL;
    *(bool *)&_altevnhandlerinstalled = false;
}

/* Mouse function call No.25: Get User Alternate Interrupt Address */

evnhand_t moui_getaltevnhandler(word evn)
{
    if (!_mouiactive || !_altevnhandlerinstalled) return NULL;
    return (evn & altevnmask) ? altevnhandler : NULL;
}

/* Mouse function call No.26: Set Mouse Sensitivity */

void moui_setsens(int xsens, int ysens, int threshold)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x1a;
    r.x.bx = xsens;
    r.x.cx = ysens;
    r.x.dx = threshold;
    mouint(r);
}

/* Mouse function call No.27: Get Mouse Sensitivity */

static void getsens(void)
{
    clearregs();
    r.x.ax = 0x1b;
    mouint(r);
}

int moui_getxsens(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    getsens();
    return r.x.bx;
}

int moui_getysens(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    getsens();
    return r.x.cx;
}

int moui_getthres(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    getsens();
    return r.x.dx;
}

/* Mouse function call No.29: Set CRT Page Number */

void moui_setpage(int page)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x1d;
    r.x.bx = page;
    mouint(r);
}

/* Mouse function call No.30: Get CRT Page Number */

int moui_getpage(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x1e;
    mouint(r);
    return r.x.bx;
}

/* Mouse function call No.31: Disable Mouse Driver */

int moui_disable(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x1f;
    mouint(r);
    return (r.x.ax == 0x001f) ? MOUI_NOERROR : MOUI_ERROR;
}

/* Mouse function call No.32: Enable Mouse Driver */

void moui_enable(void)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x20;
    mouint(r);
}

/* Mouse function call No.33: Software Reset */

int moui_reset(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x21;
    mouint(r);
    if (r.x.ax != 0xffff) return MOUI_ERROR;
    *(int *)&_mouihiddenlevel = -1;
    return r.x.bx;
}

/* Mouse function call No.34: Set Language For Messages */

void moui_setlang(int lang)
{
    if (!_mouiactive) return;
    clearregs();
    r.x.ax = 0x22;
    r.x.bx = lang;
    mouint(r);
}

/* Mouse function call No.35: Get Language Number */

int moui_getlang(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x23;
    mouint(r);
    return r.x.bx;
}

/* Mouse function call No.36: Get Driver Version, Mouse Type, And IRQ Number */

word moui_getver(void)
{
    if (!_mouiactive) return 0;
    clearregs();
    r.x.ax = 0x24;
    mouint(r);
    return r.x.bx;
}

int moui_gettype(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x24;
    mouint(r);
    return r.h.ch;
}

int moui_getirq(void)
{
    if (!_mouiactive) return MOUI_ERROR;
    clearregs();
    r.x.ax = 0x24;
    mouint(r);
    return r.h.cl;
}
