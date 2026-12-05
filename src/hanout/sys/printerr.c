/*
 *      File PRINTERR.C
 *      Function printerr
 *      '91.4.30
 *      '95.3.5
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "hanerror.h"
#include "hanmode.h"
#include "hanout.h"


void printerr(int status, const char *format, ...)
{
    char buffer[256];
    va_list arglist;

    va_start(arglist, format);
    vsprintf(buffer, format, arglist);

    puterr(buffer, status);  /* Exit */
}
