/*
 *      File HGETNUM.C
 *      Get Numeric Data
 *      '95.9.5,16
 *      '96.1.6, 2.8, 4.23,25
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"


int hgetnumdata(char *string, const char *picture)
{
    int endkey;
    xkey_t xkey;
    line_t *line;

    line = line_getnumdata(string, picture);
    if (line == NULL) return ERROR;

    do {
        getxkey(&xkey);
        endkey = line_getnumdata_c(&line, &xkey);
    } while (!line_isend(line));

    return endkey;
}
