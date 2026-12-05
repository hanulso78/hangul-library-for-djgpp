/*
 *      File HGETLVAL.C
 *      Function hgetlval
 *      '91.12.6-7
 *      '92.1.12,18
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <string.h>

#include "hanin.h"
#include "hanout.h"


bool _ignoreafterlval;  /* = false */
char _lvaltempltsym = 'X';


long hgetlval(byte *string, size_t n, const byte *prefix)
{
    bool cuttail = _cuttail;
    char *picture;
    long lval;

    picture = malloc(n + 1);
    if (picture == NULL) return MAXLONG;
    memset(picture, _lvaltempltsym, n);
    picture[n] = '\0';

    _cuttail = true;
    _endptr = string;
    if (hgetdata(string, picture) < NOERROR) return MAXLONG;
    _cuttail = cuttail;

    lval = hstrtol(string, (char **)&_endptr, _inputradix, prefix);

    free(picture);

    return ((!_ignoreafterlval && *_endptr) ? MAXLONG : lval);
}
