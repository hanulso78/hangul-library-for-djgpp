/*
 *      File HPUTLVAL.C
 *      Function hputlval
 *      '91.12.6-7
 *      '92.1.12,18
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <string.h>
#include "hanout.h"


void hputlval(long lval, const byte *prefix)
{
    byte s[33], *ps;
    int len;

    ltoa(lval, s, _outputradix);

    len = strlen(ps = s);

    if (_signafterprefix && prefix != NULL) hputs(prefix);

    if (*ps == '-') ps++, len--, _eputch('-');
    else if (_putplussign) _eputch('+');

    if (!_signafterprefix && prefix != NULL) hputs(prefix);

    if (_outputradix == 10 && _putcomma)
        for (; *ps; ps++) {
            _eputch(*ps);
            if (--len % 3 == 0 && len != 0) _eputch(',');
        }
    else hputs(ps);
}
