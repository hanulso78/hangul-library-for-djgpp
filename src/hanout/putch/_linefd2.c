/*
 *      File _LINEFD2.C
 *      Function _linefeed2
 *      '93.10.16-17
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


void _linefeed2(wincoord_t *wc, window_t *win, int *py)
{
    if (*py + win->linespace * 2 - 1 > win->bottom)
        if (win->autoscroll != NULL) {
            *py -= win->linespace;
            win->autoscroll();
            if (_hookscroll != NULL) _hookscroll(wc, win);
        }
}
