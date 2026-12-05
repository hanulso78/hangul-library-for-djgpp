/*
 *      File GETEGR.C
 *      Function getegrfont
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"


egrfont_t getegrfont(void)
{
    return _CW->EGR;
}
