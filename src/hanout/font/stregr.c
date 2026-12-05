/*
 *      File STREGR.C
 *      Store/Restore English Graphics Font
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


int _maxstoreegrfont = DEFAULT_MAXSTOREEGRFONT;
int _egrstackptr = 0;

static egrfont_t *__EGR;  /* = NULL */


int storeegrfont(void)
{
    if (__EGR == NULL) {
        __EGR = calloc(_maxstoreegrfont, sizeof(*__EGR));
        if (__EGR == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_egrstackptr >= _maxstoreegrfont)
        return (_errorcode = ERR_STACKOVER);

    __EGR[_egrstackptr++] = _CW->EGR;

    return NOERROR;
}

int restoreegrfont(void)
{
    if (_egrstackptr <= 0) return (_errorcode = ERR_TOPOFSTACK);

    _CW->EGR = __EGR[--_egrstackptr];

    return NOERROR;
}
