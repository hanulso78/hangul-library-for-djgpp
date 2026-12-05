/*
 *      File WSETTAB.C
 *      Function wsettabsize
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


void wsettabsize(window_t *win, int tabsize)
{
    if (tabsize <= 0) return;
    win->tabsize = tabsize;
}
