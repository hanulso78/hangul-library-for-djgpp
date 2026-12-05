/*
 *      File HADDFONTXF.C
 *      Function haddfontxf
 *      '94.12.30
 *      '95.1.2
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


int haddfontxf(void (*registerfont)(), void far *font, int whence)
{
    int i;

    if (whence == XFMT_NEW) {
        for (i = 0; i < XFMTMAXATTR; i++) {
            _registerfont[i] = NULL;
            _fontlist[i] = NULL;
        }
        _registerfont[0] = registerfont;
        _fontlist[0] = font;
    } else if (whence == XFMT_ADD) {
        for (i = 0; i < XFMTMAXATTR; i++)
            if (_registerfont[i] == NULL) break;
        if (i == XFMTMAXATTR) return ERROR;
        _registerfont[i] = registerfont;
        _fontlist[i] = font;
    }

    return NOERROR;
}
