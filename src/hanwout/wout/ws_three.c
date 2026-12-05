/*
 *      File WS_THREE.C
 *      Set 3D Attribute of Output Window
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


bool wisthreed(window_t *win)
{
    return (win->hanattr.threed != NULL);
}

void wsetthreed(window_t *win, int flag)
{
    if (flag != ON && flag != OFF) {
        win->lastattr = wisthreed(win);
        return;
    }
    win->lastattr = flag;
    win->isnormattr = false;
    win->hanattr.threed = (flag == ON) ? _makethreed16x16 : NULL;
    win->engattr.threed = (flag == ON) ? _makethreed8x16 : NULL;
}
