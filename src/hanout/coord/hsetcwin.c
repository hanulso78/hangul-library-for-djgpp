/*
 *      File HSETCWIN.C
 *      Function hsetcurwindow
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"


void hsetcurwindow(window_t *win)
{
    _CW = (win == NULL) ? &_defwin : win;
}
