/*
 *      File GETEGR.C
 *      Function getegrfont
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


egrfont_t wgetegrfont(window_t *win)
{
    return win->EGR;
}
