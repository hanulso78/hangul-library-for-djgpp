/*
 *      File S16REVER.C
 *      Set Reverse Attribute
 *      '95.6.7-8
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isreverse24(void)
{
    return (_CW->hanattr.reverse != NULL);
}

void hsetreverse24(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isreverse();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.reverse = flag ? _makereverse24x24 : NULL;
    _CW->engattr.reverse = flag ? _makereverse12x24 : NULL;
}
