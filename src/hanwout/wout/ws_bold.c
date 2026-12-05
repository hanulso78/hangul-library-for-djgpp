/*
 *      File WS_BOLD.C
 *      Set Bold Attribute of Output Window
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


bool wisbold(window_t *win)
{
    return (win->hanattr.bold != NULL);
}

void wsetbold(window_t *win, int flag)
{
    if (flag != ON && flag != OFF) {
        win->lastattr = wisbold(win);
        return;
    }
    win->lastattr = flag;
    win->isnormattr = false;
    win->hanattr.bold = (flag == ON) ? _makebold16x16 : NULL;
    win->engattr.bold = (flag == ON) ? _makebold8x16 : NULL;
}
