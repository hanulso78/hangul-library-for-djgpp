/*
 *      File S16FRAME.C
 *      Set Frame Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isframe(void)
{
    return (_CW->hanattr.frame != NULL);
}

void hsetframe(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isframe();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.frame = flag ? _makeframe16x16 : NULL;
    _CW->engattr.frame = flag ? _makeframe8x16 : NULL;
}
