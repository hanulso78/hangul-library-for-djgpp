/*
 *      File STRHAN.C
 *      Store/Restore Hangul Font
 *      '91.4.21, 7.10, 8.1
 *      '92.5.10,23
 *      '95.6.6
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "hancoord.h"
#include "hanerror.h"
#include "hanfont.h"
#include "_hanfont.h"


int _maxstorehanfont = DEFAULT_MAXSTOREHANFONT;
int _hanstackptr = 0;

static hanfont_t *__HAN;  /* = NULL */


int storehanfont(void)
{
    if (__HAN == NULL) {
        __HAN = calloc(_maxstorehanfont, sizeof(*__HAN));
        if (__HAN == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_hanstackptr >= _maxstorehanfont)
        return (_errorcode = ERR_STACKOVER);

    __HAN[_hanstackptr++] = _CW->HAN;

    return NOERROR;
}

int restorehanfont(void)
{
    if (_hanstackptr <= 0) return (_errorcode = ERR_TOPOFSTACK);

    _CW->HAN = __HAN[--_hanstackptr];

    return NOERROR;
}
