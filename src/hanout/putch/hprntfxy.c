/*
 *      File HPRNTFXY.C
 *      Function hprintfxy
 *      '90.7.29
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>
#include "hanout.h"


int hprintfxy(int x, int y, const byte *format, ...)
{
    byte buffer[256];
    int cnt;
    va_list arglist;

    va_start(arglist, format);
    cnt = vsprintf(buffer, format, arglist);
    hputsnxy(x, y, -1, buffer);
    va_end(arglist);

    return cnt;
}
