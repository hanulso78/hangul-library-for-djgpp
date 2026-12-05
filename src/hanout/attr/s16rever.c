/*
 *      File S16REVER.C
 *      Set Reverse Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isreverse(void)
{
    return (_CW->hanattr.reverse != NULL);
}

void hsetreverse(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isreverse();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.reverse = flag ? _makereverse16x16 : NULL;
    _CW->engattr.reverse = flag ? _makereverse8x16 : NULL;
}
