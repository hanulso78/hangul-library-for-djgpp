/*
 *      File S16THREE.C
 *      Set 3D Attribute
 *      '95.6.7-8
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isthreed24(void)
{
    return (_CW->hanattr.threed != NULL);
}

void hsetthreed24(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isthreed();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.threed = flag ? _makethreed24x24 : NULL;
    _CW->engattr.threed = flag ? _makethreed12x24 : NULL;
}
