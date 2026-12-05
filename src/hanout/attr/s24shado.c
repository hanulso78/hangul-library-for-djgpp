/*
 *      File S16SHADO.C
 *      Set Shadow Attribute
 *      '95.6.7-8
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isshadow24(void)
{
    return (_CW->hanattr.shadow != NULL);
}

void hsetshadow24(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isshadow();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.shadow = flag ? _makeshadow24x24 : NULL;
    _CW->engattr.shadow = flag ? _makeshadow12x24 : NULL;
}
