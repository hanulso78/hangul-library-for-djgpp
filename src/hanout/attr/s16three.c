/*
 *      File S16THREE.C
 *      Set 3D Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isthreed(void)
{
    return (_CW->hanattr.threed != NULL);
}

void hsetthreed(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isthreed();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.threed = flag ? _makethreed16x16 : NULL;
    _CW->engattr.threed = flag ? _makethreed8x16 : NULL;
}
