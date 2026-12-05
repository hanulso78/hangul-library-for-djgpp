/*
 *      File WPUTS.C
 *      Function wputs
 *      '92.4.25, 5.24
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hanwout.h"


void wputs(window_t *win, const byte *s)
{
    byte c;
    window_t *CW0 = _CW;

    _CW = win;
    for (; *s; s++) {
        c = *s;
        if (c >= 128) {
            if (*++s) _hputch(c, *s);
            else return;
        } else _eputch(c);
    }
    _CW = CW0;
}
