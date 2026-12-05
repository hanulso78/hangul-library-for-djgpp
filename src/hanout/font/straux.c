/*
 *      File STRAUX.C
 *      Store/Restore English Auxiliary Font
 *      '91.4.21, 8.1
 *      '92.5.10,23
 *      '95.6.6
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "hancoord.h"
#include "hanerror.h"
#include "hanfont.h"
#include "_hanfont.h"


int _maxstoreauxfont = DEFAULT_MAXSTOREAUXFONT;
int _auxstackptr = 0;

static auxfont_t *__AUX;  /* = NULL */


int storeauxfont(void)
{
    if (__AUX == NULL) {
        __AUX = calloc(_maxstoreauxfont, sizeof(*__AUX));
        if (__AUX == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_auxstackptr >= _maxstoreauxfont)
        return (_errorcode = ERR_STACKOVER);

    __AUX[_auxstackptr++] = _CW->AUX;

    return NOERROR;
}

int restoreauxfont(void)
{
    if (_auxstackptr <= 0) return (_errorcode = ERR_TOPOFSTACK);

    _CW->AUX = __AUX[--_auxstackptr];

    return NOERROR;
}
