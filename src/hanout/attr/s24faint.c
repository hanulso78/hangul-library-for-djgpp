/*
 *      File S16FAINT.C
 *      Set Faint Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isfaint24(void)
{
    return (_CW->hanattr.faint != NULL);
}

void hsetfaint24(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isfaint();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.faint = flag ? _makefaint24x24 : NULL;
    _CW->engattr.faint = flag ? _makefaint12x24 : NULL;
}
