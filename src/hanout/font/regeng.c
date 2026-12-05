/*
 *      File REGENG.C
 *      Function registerengfont
 *      '90.7.29
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"


void registerengfont(engfont_t engfont)
{
    _CW->ENG = engfont;
}
