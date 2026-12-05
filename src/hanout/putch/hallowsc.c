/*
 *      File HALLOWSC.C
 *      Function hallowautoscroll
 *      '90.8.9-10,23
 *      '91.2.13, 7.7
 *      '93.5.6
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"


void hallowautoscroll(bool allow)
{
    _CW->autoscroll = allow ? hscroll : NULL;
}
