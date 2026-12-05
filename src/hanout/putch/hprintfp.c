/*
 *      File HPRINTFP.C
 *      Function hprintfpxy
 *      '91.12.26
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>
#include "hanout.h"


int hprintfpxy(int px, int py, const byte *format, ...)
{
    byte buffer[256];
    int cnt;
    va_list arglist;

    va_start(arglist, format);
    cnt = vsprintf(buffer, format, arglist);
    hputsnpxy(px, py, -1, buffer);
    va_end(arglist);

    return cnt;
}
