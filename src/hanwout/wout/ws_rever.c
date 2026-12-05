/*
 *      File WS_REVERS.C
 *      Set Reverse Attribute of Output Window
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


bool wisreverse(window_t *win)
{
    return (win->hanattr.reverse != NULL);
}

void wsetreverse(window_t *win, int flag)
{
    if (flag != ON && flag != OFF) {
        win->lastattr = wisreverse(win);
        return;
    }
    win->lastattr = flag;
    win->isnormattr = false;
    win->hanattr.reverse = (flag == ON) ? _makereverse16x16 : NULL;
    win->engattr.reverse = (flag == ON) ? _makereverse8x16 : NULL;
}
