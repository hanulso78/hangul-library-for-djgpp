/*
 *      File HSETTAB.C
 *      Function hsettabsize
 *      '92.5.24
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"


void hsettabsize(int tabsize)
{
    if (tabsize <= 0) return;
    _CW->tabsize = tabsize;
}
