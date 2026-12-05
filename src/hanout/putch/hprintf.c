/*
 *      File HPRINTF.C
 *      Function hprintf
 *      '90.7.29
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>
#include "hanout.h"


int hprintf(const byte *format, ...)
{
    byte buffer[256];
    int cnt;
    va_list arglist;

    va_start(arglist, format);
    cnt = vsprintf(buffer, format, arglist);
    hputs(buffer);
    va_end(arglist);

    return cnt;
}
