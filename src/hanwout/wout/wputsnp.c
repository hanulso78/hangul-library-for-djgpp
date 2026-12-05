/*
 *      File WPUTSNP.C
 *      Function wputsnpxy
 *      '92.5.3,24
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hanwout.h"


void wputsnpxy(window_t *win, int px, int py, size_t n, const byte *s)
{
    window_t *CW0 = _CW;

    _CW = win;
    hputsnpxy(px, py, n, s);
    _CW = CW0;
}
