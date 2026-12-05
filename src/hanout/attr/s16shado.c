/*
 *      File S16SHADO.C
 *      Set Shadow Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isshadow(void)
{
    return (_CW->hanattr.shadow != NULL);
}

void hsetshadow(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isshadow();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.shadow = flag ? _makeshadow16x16 : NULL;
    _CW->engattr.shadow = flag ? _makeshadow8x16 : NULL;
}
