/*
 *      File S16BLOCK.C
 *      Set Block Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isblock(void)
{
    return (_CW->hanattr.block != NULL);
}

void hsetblock(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isblock();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.block = flag ? _makeblock16x16 : NULL;
    _CW->engattr.block = flag ? _makeblock8x16 : NULL;
}
