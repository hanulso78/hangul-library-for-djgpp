/*
 *      File HPRINTXF.C
 *      Function hprintxf
 *      '94.1.13, 12.30-31
 *      '95.1.1, 2.16
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>
#include "hanout.h"
#include "_hanout.h"


int hprintxf(const byte *format, ...)
{
    byte c;
    byte buffer[256];
    const byte *bufp = buffer;
    int cnt;
    va_list arglist;
    window_t savewin;

    va_start(arglist, format);
    cnt = vsprintf(buffer, format, arglist);
    va_end(arglist);

    savewin = *_CW;

    _cursormove = 0;
    while (*bufp)
        if ((c = *bufp) >= 128)
            if (*++bufp) _hputch(c, *bufp++), _cursormove = 2;
            else break;
        else if (c == '$')
            if (*(bufp + 1) == '$')
                _eputch(*++bufp), bufp++, _cursormove = 1;
            else bufp = _hsetxf(bufp, &savewin);
        else _eputch(*bufp++), _cursormove = 1;

    savewin.apx = _CW->apx;
    savewin.apy = _CW->apy;
    if (!_xfmtglobal) *_CW = savewin;
    else _xfmtglobal = false;

    return cnt;
}
