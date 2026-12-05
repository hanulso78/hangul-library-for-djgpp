/*
 *      File S16OUTLI.C
 *      Set Outline Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isoutline(void)
{
    return (_CW->hanattr.outline != NULL);
}

void hsetoutline(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isoutline();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.outline = flag ? _makeoutline16x16 : NULL;
    _CW->engattr.outline = flag ? _makeoutline8x16 : NULL;
}
