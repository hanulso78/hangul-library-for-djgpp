/*
 *      File WBCKSCR.C
 *      Function wbackscroll
 *      '92.4.25, 5.10,24
 *      Written by Inkeon Lim
 */


#include "hansw.h"
#include "hanwout.h"


void wbackscroll(window_t *win)
{
    mou_entry(win->left, win->top, win->width, win->height);

    _hbackscroll(win->left, win->top, win->width, win->height, win->linespace);
    if (_clearblankline)
        _hclrscr(win->left, win->top, win->width, win->linespace,
                 win->backcolor);

    mou_exit();
}
