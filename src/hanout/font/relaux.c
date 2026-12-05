/*
 *      File RELAUX.C
 *      Change/Release English Auxiliary Font
 *      '91.4.26
 *      '92.5.10,23
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "hancoord.h"
#include "hanfont.h"
#include "_hanfont.h"


void **_AUXp;  /* = NULL */

int _maxauxfont = DEFAULT_MAXAUXFONT;


int changeauxfont(int id)
{
    if (_AUXp[id] == NULL) return ERROR;

    _CW->AUX = _AUXp[id];

    return NOERROR;
}

void releaseauxfont(int id)
{
    if (_AUXp[id] == NULL) return;

    free(_AUXp[id]);
    if (_CW->AUX == _AUXp[id]) _CW->AUX = NULL;
    _AUXp[id] = NULL;
}
