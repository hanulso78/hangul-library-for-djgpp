/*
 *      File RELHGR.C
 *      Change/Release Hangul Graphics Font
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


void **_HGRp;  /* = NULL */

int _maxhgrfont = DEFAULT_MAXHGRFONT;


int changehgrfont(int id)
{
    if (_HGRp[id] == NULL) return ERROR;

    _CW->HGR = _HGRp[id];

    return NOERROR;
}

void releasehgrfont(int id)
{
    if (_HGRp[id] == NULL) return;

    free(_HGRp[id]);
    if (_CW->HGR == _HGRp[id]) _CW->HGR = NULL;
    _HGRp[id] = NULL;
}
