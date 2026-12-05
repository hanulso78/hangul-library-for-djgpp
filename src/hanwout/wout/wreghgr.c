/*
 *      File WREGHGR.C
 *      Function wregisterhgrfont
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


void wregisterhgrfont(window_t *win, hgrfont_t hgrfont)
{
    win->HGR = hgrfont;
}
