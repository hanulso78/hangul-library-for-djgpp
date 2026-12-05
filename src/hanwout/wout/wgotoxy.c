/*
 *      File WGOTOXY.C
 *      Function wgotoxy
 *      '92.4.25, 5.10,24
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hanwcord.h"


void wgotoxy(window_t *win, int wx, int wy)
{
    if (wx < 1 || wx > wgetmaxx(win) || wy < 1 || wy > wgetmaxy(win))
        return;

    win->apx = wx2apx(win, wx);
    win->apy = wy2apy(win, wy);
    win->hputchbuf = NUL;
}
