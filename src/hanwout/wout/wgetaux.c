/*
 *      File WGETAUX.C
 *      Function wgetauxfont
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


auxfont_t wgetauxfont(window_t *win)
{
    return win->AUX;
}
