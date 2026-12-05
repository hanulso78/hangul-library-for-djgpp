/*
 *      File WSETOUTM.C
 *      Function wsetoutputmode
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanmode.h"
#include "hanwout.h"


void wsetoutputmode(window_t *win, putfont_t *mode)
{
    if (_hanmode == 0) return;

    win->hputfont = mode->hputfont;
    win->eputfont = mode->eputfont;
    win->charspace = mode->charspace;
    win->linespace = mode->linespace;
}
