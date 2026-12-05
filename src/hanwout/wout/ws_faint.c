/*
 *      File WS_FAINT.C
 *      Set Faint Attribute of Output Window
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


bool wisfaint(window_t *win)
{
    return (win->hanattr.faint != NULL);
}

void wsetfaint(window_t *win, int flag)
{
    if (flag != ON && flag != OFF) {
        win->lastattr = wisfaint(win);
        return;
    }
    win->lastattr = flag;
    win->isnormattr = false;
    win->hanattr.faint = (flag == ON) ? _makefaint16x16 : NULL;
    win->engattr.faint = (flag == ON) ? _makefaint8x16 : NULL;
}
