/*
 *      File UNGETXCH.C
 *      Function ungetxch
 *      '92.2.19
 *      '93.3.25
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#include "hanget.h"
#include "_hanout.h"


int ungetxch(int c)
{
    if (_unbegotext.key != 0) return ERROR;
    _unbegotext.key = c;
    _unbegotext.scan = 0;
    _unbegotext.status = 0;

    return NOERROR;
}
