/*
 *      File HGETLN.C
 *      Get Line (Compact Version)
 *      '95.8.26, 9.1-2,16
 *      '96.1.6, 2.8, 4.23,25
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"


int hgetln(byte *string, size_t n)
{
    int endkey;
    xkey_t xkey;
    line_t *line;

    line = line_getln(string, n);
    if (line == NULL) return ERROR;

    do {
        getxkey(&xkey);
        endkey = line_getln_c(&line, &xkey);
    } while (!line_isend(line));

    return endkey;
}
