/*
 *      File WPUTSP.C
 *      Function wputspxy
 *      '92.5.3,24
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hanwout.h"


void wputspxy(window_t *win, int px, int py, const byte *s)
{
    window_t *CW0 = _CW;

    _CW = win;
    hputsnpxy(px, py, -1, s);
    _CW = CW0;
}
