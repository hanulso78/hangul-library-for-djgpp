/*
 *      File S16OUTLI.C
 *      Set Outline Attribute
 *      '95.6.7-8
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isoutline24(void)
{
    return (_CW->hanattr.outline != NULL);
}

void hsetoutline24(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isoutline();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.outline = flag ? _makeoutline24x24 : NULL;
    _CW->engattr.outline = flag ? _makeoutline12x24 : NULL;
}
