/*
 *      File HSETCMOD.C
 *      Function hsetcursormode
 *      '92.4.28, 5.2,10
 *      '95.8.20, 9.1-2
 *      Written by Inkeon Lim
 */


#include <stdlib.h>

#include "hancoord.h"
#include "hanerror.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"


static int _cursormode = CM_BUFFERED;
byte *_cursorscrbuf = NULL;
int _cursorwidth = 8, _cursorheight = 16;
int _cursorstart = 14, _cursorend = 15;


int hsetcursormode(int cursormode)
{
    int size;

    if (_cursorscrbuf != NULL) free(_cursorscrbuf);
    _cursorscrbuf = NULL;

    switch (cursormode) {
    case CM_BUFFERED:
        csr_show = csr_buf_show;
        csr_remove = csr_buf_remove;
        break;
    case CM_DIRECTUNDER:
        size = (int)himagesize(0, 0, -(_CW->charspace * 2), -_CW->linespace);
        _cursorscrbuf = malloc(size);
        if (_cursorscrbuf == NULL) return (_errorcode = ERR_OUTOFMEM);
        _cursorwidth = _CW->charspace;
        _cursorheight = _CW->linespace;
        _cursorstart = _CW->linespace - 2;
        _cursorend = _CW->linespace - 1;
        csr_show = csr_direct_show;
        csr_remove = csr_direct_remove;
        break;
    default:
        return (_errorcode = ERR_OUTOFRANGE);
    }

    _cursormode = cursormode;

    return (_errorcode = NOERROR);
}

int hgetcursormode(void)
{
    return _cursormode;
}
