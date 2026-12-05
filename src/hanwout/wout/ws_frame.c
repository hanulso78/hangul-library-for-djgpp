/*
 *      File WS_FRAME.C
 *      Set Frame Attribute of Output Window
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


bool wisframe(window_t *win)
{
    return (win->hanattr.frame != NULL);
}

void wsetframe(window_t *win, int flag)
{
    if (flag != ON && flag != OFF) {
        win->lastattr = wisframe(win);
        return;
    }
    win->lastattr = flag;
    win->isnormattr = false;
    win->hanattr.frame = (flag == ON) ? _makeframe16x16 : NULL;
    win->engattr.frame = (flag == ON) ? _makeframe8x16 : NULL;
}
