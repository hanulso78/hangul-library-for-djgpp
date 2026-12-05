/*
 *      File HGETDVAL.C
 *      Function hgetdval
 *      '91.12.8
 *      '92.1.13,18
 *      '94.5.11
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <float.h>
#include <string.h>

#include "hanin.h"
#include "hanout.h"


bool _ignoreafterdval;  /* = false */
char _dvaltempltsym = 'X';


double hgetdval(byte *string, size_t n, const byte *prefix)
{
    bool cuttail = _cuttail;
    char *picture;
    double dval;

    picture = malloc(n + 1);
    if (picture == NULL) return DBL_MAX;
    memset(picture, _dvaltempltsym, n);
    picture[n] = '\0';

    _cuttail = true;
    _endptr = string;
    if (hgetdata(string, picture) < NOERROR) return DBL_MAX;
    _cuttail = cuttail;

    dval = hstrtod(string, (char **)&_endptr, prefix);

    free(picture);

    return ((!_ignoreafterdval && *_endptr) ? DBL_MAX : dval);
}
