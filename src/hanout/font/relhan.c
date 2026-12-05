/*
 *      File RELHAN.C
 *      Change/Release Hangul Font
 *      '90.7.25
 *      '92.5.10,23
 *      '93.4.4
 *      '95.6.6-7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "hancoord.h"
#include "hanfont.h"
#include "_hanfont.h"


hanfontinfo_t *_HANp;  /* = NULL */

int _maxhanfont = DEFAULT_MAXHANFONT;


int changehanfont(int id)
{
    if (_HANp[id].header == NULL) return ERROR;

    _CW->HAN = &_HANp[id];

    return NOERROR;
}

void releasehanfont(int id)
{
    if (_HANp[id].header == NULL) return;

    free((void *)_HANp[id].header);
    _HANp[id].header = NULL;
    if (_CW->HAN == &_HANp[id]) _CW->HAN = NULL;
}
