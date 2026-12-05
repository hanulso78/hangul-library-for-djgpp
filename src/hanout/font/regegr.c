/*
 *      File REGEGR.C
 *      Function registeregrfont
 *      '90.7.29
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"


void registeregrfont(egrfont_t egrfont)
{
    _CW->EGR = egrfont;
}
