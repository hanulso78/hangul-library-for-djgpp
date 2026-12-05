/*
 *      File S16UNDER.C
 *      Set Underline Attribute
 *      '95.6.7-8
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isunder24(void)
{
    return (_CW->hanattr.under != NULL);
}

void hsetunder24(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isunder();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.under = flag ? _makeunder24x24 : NULL;
    _CW->engattr.under = flag ? _makeunder12x24 : NULL;
}
