/*
 *      File GETHAN.C
 *      Function gethanfont
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


hanfont_t wgethanfont(window_t *win)
{
    return win->HAN;
}
