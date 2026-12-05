/*
 *      File WSETJUST.C
 *      Function wsettextjustify
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


void wsettextjustify(window_t *win, int horiz)
{
    if (horiz < LEFT_TEXT || horiz > RIGHT_TEXT) return;
    win->textjustify = horiz;
}
