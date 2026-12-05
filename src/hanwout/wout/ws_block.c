/*
 *      File WS_BLOCK.C
 *      Set Block Attribute of Output Window
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


bool wisblock(window_t *win)
{
    return (win->hanattr.block != NULL);
}

void wsetblock(window_t *win, int flag)
{
    if (flag != ON && flag != OFF) {
        win->lastattr = wisblock(win);
        return;
    }
    win->lastattr = flag;
    win->isnormattr = false;
    win->hanattr.block = (flag == ON) ? _makeblock16x16 : NULL;
    win->engattr.block = (flag == ON) ? _makeblock8x16 : NULL;
}
