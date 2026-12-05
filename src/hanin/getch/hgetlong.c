/*
 *      File HGETLONG.C
 *      Get Long Line
 *      '95.9.1-2,16
 *      '96.1.6, 2.8, 4.23,25
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"


int hgetlongline(byte *string, size_t maxlen, size_t fieldlen)
{
    int endkey;
    xkey_t xkey;
    line_t *line;

    line = line_getlongline(string, maxlen, fieldlen);
    if (line == NULL) return ERROR;

    do {
        getxkey(&xkey);
        endkey = line_getlongline_c(&line, &xkey);
    } while (!line_isend(line));

    return endkey;
}
