/*
 *      File GETHGR.C
 *      Function gethgrfont
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


hgrfont_t wgethgrfont(window_t *win)
{
    return win->HGR;
}
