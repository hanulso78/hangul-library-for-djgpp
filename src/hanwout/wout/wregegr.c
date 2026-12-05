/*
 *      File WREGEGR.C
 *      Function wregisteregrfont
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


void wregisteregrfont(window_t *win, egrfont_t egrfont)
{
    win->EGR = egrfont;
}
