/*
 *      File WS_SHADO.C
 *      Set Shadow Attribute of Output Window
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


bool wisshadow(window_t *win)
{
    return (win->hanattr.shadow != NULL);
}

void wsetshadow(window_t *win, int flag)
{
    if (flag != ON && flag != OFF) {
        win->lastattr = wisshadow(win);
        return;
    }
    win->lastattr = flag;
    win->isnormattr = false;
    win->hanattr.shadow = (flag == ON) ? _makeshadow16x16 : NULL;
    win->engattr.shadow = (flag == ON) ? _makeshadow8x16 : NULL;
}
