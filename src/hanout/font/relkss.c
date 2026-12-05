/*
 *      File RELKSS.C
 *      Change/Release KS Special Graphics Font
 *      '93.5.6
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "hancoord.h"
#include "hanfont.h"
#include "_hanfont.h"


void **_KSSp;  /* = NULL */

int _maxkssfont = DEFAULT_MAXKSSFONT;


int changekssfont(int id)
{
    if (_KSSp[id] == NULL) return ERROR;

    _CW->KSS = _KSSp[id];

    return NOERROR;
}

void releasekssfont(int id)
{
    if (_KSSp[id] == NULL) return;

    free(_KSSp[id]);
    if (_CW->KSS == _KSSp[id]) _CW->KSS = NULL;
    _KSSp[id] = NULL;
}
