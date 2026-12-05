/*
 *      File WPUTSNXY.C
 *      Function wputsnxy
 *      '92.5.3,24
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hanwout.h"


void wputsnxy(window_t *win, int x, int y, size_t n, const byte *s)
{
    window_t *CW0 = _CW;

    _CW = win;
    hputsnxy(x, y, n, s);
    _CW = CW0;
}
