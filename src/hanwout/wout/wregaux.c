/*
 *      File WREGAUX.C
 *      Function wregisterauxfont
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


void wregisterauxfont(window_t *win, auxfont_t auxfont)
{
    win->AUX = auxfont;
}
