/*
 *      File WEPUTSXY.C
 *      Function weputsxy
 *      '92.5.3,24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwcord.h"
#include "hanwout.h"


void weputsxy(window_t *win, int x, int y, const byte *s)
{
    window_t *CW0 = _CW;

    _CW = win;
    eputsxy(x, y, s);
    _CW = CW0;
}
