/*
 *      File GETKSS.C
 *      Function getkssfont
 *      '92.5.13
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"


kssfont_t getkssfont(void)
{
    return _CW->KSS;
}
