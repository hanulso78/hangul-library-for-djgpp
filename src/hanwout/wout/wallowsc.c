/*
 *      File WALLOWSC.C
 *      Function wallowautoscroll
 *      '93.7.13
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"


void wallowautoscroll(window_t *win, bool allow)
{
    win->autoscroll = allow ? hscroll : NULL;
}
