/*
 *      File S16BOLD.C
 *      Make Bold Attribute
 *      '92.5.24
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


bool isbold24(void)
{
    return (_CW->hanattr.bold != NULL);
}

void hsetbold24(bool flag)
{
    if (flag != ON && flag != OFF) {
        _CW->lastattr = isbold();
        return;
    }
    _CW->lastattr = flag;
    _CW->isnormattr = false;
    _CW->hanattr.bold = flag ? _makebold24x24 : NULL;
    _CW->engattr.bold = flag ? _makebold12x24 : NULL;
}
