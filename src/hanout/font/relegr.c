/*
 *      File RELEGR.C
 *      Change/Release English Graphics Font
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


void **_EGRp;  /* = NULL */

int _maxegrfont = DEFAULT_MAXEGRFONT;


int changeegrfont(int id)
{
    if (_EGRp[id] == NULL) return ERROR;

    _CW->EGR = _EGRp[id];

    return NOERROR;
}

void releaseegrfont(int id)
{
    if (_EGRp[id] == NULL) return;

    free(_EGRp[id]);
    if (_CW->EGR == _EGRp[id]) _CW->EGR = NULL;
    _EGRp[id] = NULL;
}
