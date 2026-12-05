/*
 *      File WPUTSXY.C
 *      Function wputsxy
 *      '92.5.3,24
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hanwout.h"


void wputsxy(window_t *win, int x, int y, const byte *s)
{
    window_t *CW0 = _CW;

    _CW = win;
    hputsnxy(x, y, -1, s);
    _CW = CW0;
}
