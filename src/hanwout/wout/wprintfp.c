/*
 *      File WPRINTFP.C
 *      Function wprintfpxy
 *      '92.5.3,24
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>
#include "hanwout.h"


int wprintfpxy(window_t *win, int px, int py, const byte *format, ...)
{
    byte buffer[1024];
    int cnt;
    va_list arglist;

    va_start(arglist, format);
    cnt = vsprintf(buffer, format, arglist);
    wputsnpxy(win, px, py, -1, buffer);
    va_end(arglist);

    return cnt;
}
