/*
 *      File HNORMATR.C
 *      Function hnormattr
 *      '91.4.21, 9.15, 10.17
 *      '92.5.10,23
 *      Written by Inkeon Lim
 */


#include <string.h>
#include "hancoord.h"
#include "hanout.h"


void hnormattr(void)
{
    _CW->isnormattr = true;
    _CW->lastattr = false;
    memset(&_CW->hanattr, 0x00, sizeof(_CW->hanattr));
    memset(&_CW->engattr, 0x00, sizeof(_CW->engattr));
}
