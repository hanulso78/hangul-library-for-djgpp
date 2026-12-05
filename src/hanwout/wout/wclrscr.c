/*
 *      File WCLRSCR.C
 *      Function wclrscr
 *      '92.4.25, 5.24
 *      Written by Inkeon Lim
 */


#include "hansw.h"
#include "hanwcord.h"
#include "hanwout.h"


void wclrscr(window_t *win)
{
    mou_entry(win->left, win->top, win->width, win->height);

    _hclrscr(win->left, win->top, win->width, win->height, win->backcolor);

    mou_exit();

    wgotoxy(win, 1, 1);
}
