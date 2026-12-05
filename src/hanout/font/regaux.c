/*
 *      File REGAUX.C
 *      Function registerauxfont
 *      '90.7.29
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"


void registerauxfont(auxfont_t auxfont)
{
    _CW->AUX = auxfont;
}
