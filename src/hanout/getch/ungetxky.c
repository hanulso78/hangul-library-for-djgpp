/*
 *      File UNGETXKY.C
 *      Function ungetxkey
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#include "hanget.h"
#include "_hanout.h"


int ungetxkey(xkey_t *xkey)
{
    if (_unbegotext.key != 0) return ERROR;
    _unbegotext = *xkey;

    return NOERROR;
}
