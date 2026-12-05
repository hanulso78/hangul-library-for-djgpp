/*
 *      File HSCANF.C
 *      Function hscanf
 *      '91.7.18
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>

#include "hanin.h"


int hscanf(const byte *format, ...)
{
    byte buffer[256];
    int cnt;
    va_list arglist;

    va_start(arglist, format);
    hgets(buffer);
    cnt = vsscanf(buffer, format, arglist);
    va_end(arglist);

    return cnt;
}
