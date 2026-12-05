/*
 *      File WREGENG.C
 *      Function wregisterengfont
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


void wregisterengfont(window_t *win, engfont_t engfont)
{
    win->ENG = engfont;
}
