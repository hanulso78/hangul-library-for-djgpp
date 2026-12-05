/*
 *      File STRKSS.C
 *      Store/Restore KS Special Character Font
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


int _maxstorekssfont = DEFAULT_MAXSTOREKSSFONT;
int _kssstackptr = 0;

static kssfont_t *__KSS;  /* = NULL */


int storekssfont(void)
{
    if (__KSS == NULL) {
        __KSS = calloc(_maxstorekssfont, sizeof(*__KSS));
        if (__KSS == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_kssstackptr >= _maxstorekssfont)
        return (_errorcode = ERR_STACKOVER);

    __KSS[_kssstackptr++] = _CW->KSS;

    return NOERROR;
}

int restorekssfont(void)
{
    if (_kssstackptr <= 0) return (_errorcode = ERR_TOPOFSTACK);

    _CW->KSS = __KSS[--_kssstackptr];

    return NOERROR;
}
