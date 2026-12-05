/*
 *      File HSETCBUF.C
 *      Function hsetcursorbuf
 *      '95.8.25-26
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "_hanin.h"


void hsetcursorbuf(const byte *cursorbuf)
{
    _cursorbuf = cursorbuf;
}
