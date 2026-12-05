/*
 *      File HGETLINE.C
 *      Get Line
 *      '95.8.27, 9.1-2,16
 *      '96.1.6, 2.8, 4.23,25
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"


int hgetline(byte *string, size_t n)
{
    int endkey;
    xkey_t xkey;
    line_t *line;

    line = line_getline(string, n);
    if (line == NULL) return ERROR;

    do {
        getxkey(&xkey);
        endkey = line_getline_c(&line, &xkey);
    } while (!line_isend(line));

    return endkey;
}
