/*
 *      File WS_UNDER.C
 *      Set Underline Attribute of Output Window
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


bool wisunder(window_t *win)
{
    return (win->hanattr.under != NULL);
}

void wsetunder(window_t *win, int flag)
{
    if (flag != ON && flag != OFF) {
        win->lastattr = wisunder(win);
        return;
    }
    win->lastattr = flag;
    win->isnormattr = false;
    win->hanattr.under = (flag == ON) ? _makeunder16x16 : NULL;
    win->engattr.under = (flag == ON) ? _makeunder8x16 : NULL;
}
