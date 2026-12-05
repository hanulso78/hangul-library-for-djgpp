/*
 *      File GETAUX.C
 *      Function getauxfont
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"


auxfont_t getauxfont(void)
{
    return _CW->AUX;
}
