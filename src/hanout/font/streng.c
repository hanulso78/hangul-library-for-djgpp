/*
 *      File STRENG.C
 *      Store/Restore English Font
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


int _maxstoreengfont = DEFAULT_MAXSTOREENGFONT;
int _engstackptr = 0;

static engfont_t *__ENG;  /* = NULL */


int storeengfont(void)
{
    if (__ENG == NULL) {
        __ENG = calloc(_maxstoreengfont, sizeof(*__ENG));
        if (__ENG == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_engstackptr >= _maxstoreengfont)
        return (_errorcode = ERR_STACKOVER);

    __ENG[_engstackptr++] = _CW->ENG;

    return NOERROR;
}

int restoreengfont(void)
{
    if (_engstackptr <= 0) return (_errorcode = ERR_TOPOFSTACK);

    _CW->ENG = __ENG[--_engstackptr];

    return NOERROR;
}
