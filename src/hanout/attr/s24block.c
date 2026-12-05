/*
 *      File S16BLOCK.C
 *      Set Block Attribute
 *      '95.6.7-8
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isblock24(void)
{
    return (_CW->hanattr.block != NULL);
}

void hsetblock24(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isblock();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.block = flag ? _makeblock24x24 : NULL;
    _CW->engattr.block = flag ? _makeblock12x24 : NULL;
}
