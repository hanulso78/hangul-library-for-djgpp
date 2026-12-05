/*
 *      File REGKSS.C
 *      Function registerkssfont
 *      '92.5.13
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"


void registerkssfont(kssfont_t kssfont)
{
    _CW->KSS = kssfont;
}
