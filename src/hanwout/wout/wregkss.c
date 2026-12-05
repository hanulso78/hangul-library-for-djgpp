/*
 *      File WREGKSS.C
 *      Function wregisterkssfont
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


void wregisterkssfont(window_t *win, kssfont_t kssfont)
{
    win->KSS = kssfont;
}
