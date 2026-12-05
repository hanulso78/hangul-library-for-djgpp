/*
 *      File WS_OUTLI.C
 *      Set Outline Attribute of Output Window
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


bool wisoutline(window_t *win)
{
    return (win->hanattr.outline != NULL);
}

void wsetoutline(window_t *win, int flag)
{
    if (flag != ON && flag != OFF) {
        win->lastattr = wisoutline(win);
        return;
    }
    win->lastattr = flag;
    win->isnormattr = false;
    win->hanattr.outline = (flag == ON) ? _makeoutline16x16 : NULL;
    win->engattr.outline = (flag == ON) ? _makeoutline8x16 : NULL;
}
