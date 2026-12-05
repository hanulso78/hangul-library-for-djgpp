/*
 *      File HPRNTXFP.C
 *      Function hprintxfpxy
 *      '94.12.30-31
 *      '95.1.1,14, 2.16
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include <stdio.h>
#include "hanout.h"
#include "_hanout.h"


int hprintxfpxy(int px, int py, const byte *format, ...)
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

    if (px < 0 || py < 0) return cnt;

    savewin = *_CW;

    hgotopxy(px, py);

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

    if (_xfmtglobal) {
        _CW->apx = savewin.apx;
        _CW->apy = savewin.apy;
        _xfmtglobal = false;
    } else *_CW = savewin;

    return cnt;
}
