/*
 *      File RELENG.C
 *      Change/Release English Font
 *      '90.7.23
 *      '91.4.22
 *      '92.5.10,23
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "hancoord.h"
#include "hanfont.h"
#include "_hanfont.h"


void **_ENGp;  /* = NULL */

int _maxengfont = DEFAULT_MAXENGFONT;


int changeengfont(int id)
{
    if (_ENGp[id] == NULL) return ERROR;

    _CW->ENG = _ENGp[id];

    return NOERROR;
}

void releaseengfont(int id)
{
    if (_ENGp[id] == NULL) return;

    free(_ENGp[id]);
    if (_CW->ENG == _ENGp[id]) _CW->ENG = NULL;
    _ENGp[id] = NULL;
}
