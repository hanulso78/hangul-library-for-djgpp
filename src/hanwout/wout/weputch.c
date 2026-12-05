/*
 *      File WEPUTCH.C
 *      Function weputch
 *      '92.5.3,24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwcord.h"
#include "hanwout.h"


int weputch(window_t *win, int c)
{
    window_t *CW0 = _CW;

    _CW = win;
    eputch(c);
    _CW = CW0;

    return c;
}
