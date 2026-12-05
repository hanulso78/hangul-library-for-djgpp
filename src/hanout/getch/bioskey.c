/*
 *      File BIOSKEY.C
 *      Keyboard BIOS interface
 *
 *      DJGPP port (the original was inline assembly around INT 16h).
 *
 *      cmd 0: read a key (waits)     -> key code, -1 if <Ctrl-Break>
 *      cmd 1: check for a key        -> key code, -1 if <Ctrl-Break>,
 *                                       0 if no key is waiting
 *      cmd 2: shift status
 *
 *      The key code is the 16-bit value of AX (scan code in the high
 *      byte) as a non-negative int.  With a 16-bit int the original
 *      returned 0xffff for <Ctrl-Break>, which callers compare with -1.
 *
 *      While waiting for a key the idle hook runs, which keeps the mouse
 *      alive (see moui.c).
 */


#include <dpmi.h>
#include "hanget.h"
#include "_hanout.h"

xkey_t _unbegotext;  /* {0, 0} */

void (*hl_idlehook)(void);  /* = NULL */

static int extended = -1;   /* Extended keyboard BIOS supported */

static bool keywaiting(int *key)
{
    __dpmi_regs r;

    memset(&r, 0, sizeof(r));
    r.h.ah = extended ? 0x11 : 0x01;
    __dpmi_int(0x16, &r);
    if (r.x.flags & 0x0040) return false;   /* Zero flag: no key */
    *key = r.x.ax;
    return true;
}

int _bioskey(int cmd)
{
    __dpmi_regs r;
    int key = 0;

    if (extended < 0) {
        /* If AX != 1200H, extended keyboard BIOS supported */
        memset(&r, 0, sizeof(r));
        r.x.ax = 0x1200;    /* Extended Shift Status */
        __dpmi_int(0x16, &r);
        extended = (r.x.ax != 0x1200);
    }

    hl_idle();
    switch (cmd & 0x03) {
    case 0:
        while (!keywaiting(&key)) {
            hl_idle();
            __dpmi_yield();
        }
        memset(&r, 0, sizeof(r));
        r.h.ah = extended ? 0x10 : 0x00;
        __dpmi_int(0x16, &r);
        return (r.x.ax != 0) ? r.x.ax : -1;
    case 1:
        if (!keywaiting(&key)) return 0;
        return (key != 0) ? key : -1;
    default:
        memset(&r, 0, sizeof(r));
        r.h.ah = extended ? 0x12 : 0x02;
        __dpmi_int(0x16, &r);
        return r.x.ax;
    }
}
