/*
 *      File HADDATTR.C
 *      Function haddattrxf
 *      '94.12.30
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


int haddattrxf(void (*attr)(bool), int whence)
{
    int i;

    if (whence == XFMT_NEW) {
        for (i = 0; i < XFMTMAXATTR; i++)
            _setattr[i] = NULL;
        _setattr[0] = attr;
    } else if (whence == XFMT_ADD) {
        for (i = 0; i < XFMTMAXATTR; i++)
            if (_setattr[i] == NULL) break;
        if (i == XFMTMAXATTR) return ERROR;
        _setattr[i] = attr;
    }

    return NOERROR;
}
