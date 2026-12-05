/*
 *      File WGOTOP.C
 *      Function wgotopxy
 *      '92.4.24-25, 5.10,24
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hanwcord.h"


void wgotopxy(window_t *win, int wpx, int wpy)
{
    if (wpx < 0 || wpx > wgetmaxpx(win) || wpy < 0 || wpy > wgetmaxpy(win))
        return;

    win->apx = wpx2apx(win, wpx);
    win->apy = wpy2apy(win, wpy);
    win->hputchbuf = NUL;
}
