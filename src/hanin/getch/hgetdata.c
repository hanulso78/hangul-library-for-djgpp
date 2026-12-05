/*
 *      File HGETDATA.C
 *      Get Line Input with Picture
 *      '95.9.3,16
 *      '96.1.6, 2.8, 4.23,25
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"


int hgetdata(byte *string, const byte *picture)
{
    int endkey;
    xkey_t xkey;
    line_t *line;

    line = line_getdata(string, picture);
    if (line == NULL) return ERROR;

    do {
        getxkey(&xkey);
        endkey = line_getdata_c(&line, &xkey);
    } while (!line_isend(line));

    return endkey;
}
