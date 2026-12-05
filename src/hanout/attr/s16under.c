/*
 *      File S16UNDER.C
 *      Set Underline Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isunder(void)
{
    return (_CW->hanattr.under != NULL);
}

void hsetunder(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isunder();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.under = flag ? _makeunder16x16 : NULL;
    _CW->engattr.under = flag ? _makeunder8x16 : NULL;
}
