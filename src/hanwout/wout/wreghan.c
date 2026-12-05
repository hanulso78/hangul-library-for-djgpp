/*
 *      File WREGHAN.C
 *      Function wregisterhanfont
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanfont.h"
#include "hanwcord.h"
#include "hanwout.h"


void wregisterhanfont(window_t *win, hanfont_t hanfont)
{
    window_t *CW0 = _CW;

    _CW = win;
    registerhanfont(hanfont);
    _CW = CW0;
}
