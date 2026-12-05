/*
 *      File STRHGR.C
 *      Store/Restore Hangul Graphics Font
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


int _maxstorehgrfont = DEFAULT_MAXSTOREHGRFONT;
int _hgrstackptr = 0;

static hgrfont_t *__HGR;  /* = NULL */


int storehgrfont(void)
{
    if (__HGR == NULL) {
        __HGR = calloc(_maxstorehgrfont, sizeof(*__HGR));
        if (__HGR == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_hgrstackptr >= _maxstorehgrfont)
        return (_errorcode = ERR_STACKOVER);

    __HGR[_hgrstackptr++] = _CW->HGR;

    return NOERROR;
}

int restorehgrfont(void)
{
    if (_hgrstackptr <= 0) return (_errorcode = ERR_TOPOFSTACK);

    _CW->HGR = __HGR[--_hgrstackptr];

    return NOERROR;
}
