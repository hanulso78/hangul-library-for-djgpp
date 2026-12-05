/*
 *      File HPUTDVAL.C
 *      Function hputdval
 *      '92.1.18-19
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include <float.h>
#include <stdlib.h>
#include <string.h>
#include "hanout.h"


const char *_hugedval = "+OVERFLOW";


int hputdval(double dval, int width, int prec, const byte *prefix)
{
    bool minus;
    byte *ps, c;
    int dec;
    int signwidth, prefixwidth, intwidth;
    int fullwidth, spacewidth;

    ps = fcvt(dval, DBL_DIG, &dec, (int *)&minus);

    intwidth = (dec > 0) ? dec : 1;

    if (intwidth + prec > DBL_DIG) {
        hputch(-1);
        for (fullwidth = 0; (c = _hugedval[fullwidth]) != 0; fullwidth++) {
            if (c == '+' && minus) hputch('-');
            else hputch(c);
        }
        hputch(-1);

        return fullwidth;
    }

    prefixwidth = strlen(prefix);
    signwidth = minus || _putplussign;
    fullwidth = signwidth + prefixwidth + intwidth + (intwidth - 1) / 3 + prec;
    spacewidth = width - fullwidth;

    while (spacewidth-- > 0) _eputch(' ');

    if (_signafterprefix && prefix != NULL) hputs(prefix);

    if (minus) _eputch('-');
    else if (_putplussign) _eputch('+');

    if (!_signafterprefix && prefix != NULL) hputs(prefix);

    if (dec <= 0) {
        hputs("0.");
        while (dec < 0 && prec > 0) {
            _eputch('0');
            dec++, prec--;
        }
    } else {
        while (dec-- > 0) {
            _eputch(*ps++);
            if (--intwidth % 3 == 0 && intwidth != 0) _eputch(',');
        }
        _eputch('.');
    }
    while (prec-- > 0) _eputch(*ps++);

    return fullwidth;
}
