/*
 *      File S16FAINT.C
 *      Set Faint Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isfaint(void)
{
    return (_CW->hanattr.faint != NULL);
}

void hsetfaint(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isfaint();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.faint = flag ? _makefaint16x16 : NULL;
    _CW->engattr.faint = flag ? _makefaint8x16 : NULL;
}
