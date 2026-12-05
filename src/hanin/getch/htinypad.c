/*
 *      File HTINYPAD.C
 *      Tiny Notepad (Non-scroll Version)
 *      '95.9.2-3,16
 *      '96.1.6, 2.8, 4.23,25
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"


int htinypad(tpadinfo_t *tpadinfo)
{
    int endkey;
    xkey_t xkey;
    line_t *line;

    line = line_tinypad(tpadinfo);
    if (line == NULL) return ERROR;

    do {
        getxkey(&xkey);
        endkey = line_tinypad_c(&line, &xkey);
    } while (!line_isend(line));

    _finalkey = _lastkey;

    return endkey;
}
