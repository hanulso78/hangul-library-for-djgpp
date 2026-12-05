/*
 *      File WPRNTFXY.C
 *      Function wprintfxy
 *      '92.5.3,24
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>
#include "hanwout.h"


int wprintfxy(window_t *win, int x, int y, const byte *format, ...)
{
    byte buffer[1024];
    int cnt;
    va_list arglist;

    va_start(arglist, format);
    cnt = vsprintf(buffer, format, arglist);
    wputsnxy(win, x, y, -1, buffer);
    va_end(arglist);

    return cnt;
}
