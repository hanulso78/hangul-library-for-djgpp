/*
 *      File HSTRTOD.C
 *      Function hstrtod
 *      '91.12.7-8
 *      '92.1.12,18
 *      Written by Inkeon Lim
 */


#include <ctype.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>

#include "hanin.h"


static char *_strskipspace(const char *s);


double hstrtod(char *s, char **endptr, const char *prefix)
{
    char *ps, *tempptr;
    double val, sign = 1.0;

    ps = _strskipspace(s);

    if (*ps == '+') ps++;
    else if (*ps == '-') ps++, sign *= -1.0;

    ps = _strskipspace(ps);

    ps = strskip(ps, prefix);

    ps = _strskipspace(ps);

    if (*ps == '+') ps++;
    else if (*ps == '-') ps++, sign *= -1.0;

    ps = _strskipspace(ps);

    tempptr = ps;
    while (isdigit((byte)*tempptr) || *tempptr == ',' || *tempptr == '.')
        if (*tempptr == ',') strcpy(tempptr, tempptr + 1);
        else tempptr++;

    val = strtod(ps, &tempptr) * sign;

    if (ps == tempptr) {
        val = DBL_MAX;
        *endptr = s;
    } else *endptr = tempptr;

    return val;
}

static char *_strskipspace(const char *s)
{
    while (isspace((byte)*s)) s++;

    return ((char *)s);
}
