/*
 *      File WEPUTSP.C
 *      Function weputspxy
 *      '92.5.3,24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwcord.h"
#include "hanwout.h"


void weputspxy(window_t *win, int px, int py, const byte *s)
{
    window_t *CW0 = _CW;

    _CW = win;
    eputspxy(px, py, s);
    _CW = CW0;
}
