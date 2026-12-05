/*
 *      File _LINEFD.C
 *      Function _linefeed
 *      '91.4.21, 10.22
 *      '92.4.23, 5.10
 *      '93.1.5, 5.6,24-25
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


void (*_hookscroll)(wincoord_t *wc, window_t *win);  /* = NULL */


void _linefeed(wincoord_t *wc, window_t *win, int *py)
{
    *py += win->linespace;
    if (*py + win->linespace - 1 > win->bottom) {
        *py -= win->linespace;
        if (win->autoscroll != NULL) {
            win->autoscroll();
            if (_hookscroll != NULL) _hookscroll(wc, win);
        }
    }
}
