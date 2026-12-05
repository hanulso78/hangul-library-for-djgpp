/*
 *      File WNORMATR.C
 *      Function wnormattr
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include <string.h>
#include "hanwout.h"


void wnormattr(window_t *win)
{
    win->isnormattr = true;
    win->lastattr = false;
    memset(&win->hanattr, 0x00, sizeof(win->hanattr));
    memset(&win->engattr, 0x00, sizeof(win->engattr));
}
