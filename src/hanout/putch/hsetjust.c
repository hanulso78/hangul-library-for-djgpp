/*
 *      File HSETJUST.C
 *      Function hsettextjustify
 *      '90.7.29
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


void hsettextjustify(int horiz)
{
    if (horiz < LEFT_TEXT || horiz > RIGHT_TEXT) return;
    _CW->textjustify = horiz;
}
