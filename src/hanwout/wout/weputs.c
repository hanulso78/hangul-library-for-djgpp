/*
 *      File WEPUTS.C
 *      Function weputs
 *      '92.4.25, 5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwcord.h"
#include "hanwout.h"


void weputs(window_t *win, const byte *s)
{
    window_t *CW0 = _CW;

    _CW = win;
    while (*s) _eputch(*s++);
    _CW = CW0;
}
