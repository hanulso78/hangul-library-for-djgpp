/*
 *      File WPRINTF.C
 *      Function wprintf
 *      '92.4.25, 5.24
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>
#include "hanwout.h"


int wprintf(window_t *win, const byte *format, ...)
{
    byte buffer[1024];
    int cnt;
    va_list arglist;

    va_start(arglist, format);
    cnt = vsprintf(buffer, format, arglist);
    wputs(win, buffer);
    va_end(arglist);

    return cnt;
}
