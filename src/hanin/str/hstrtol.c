/*
 *      File HSTRTOL.C
 *      Function hstrtol
 *      '91.12.6-7
 *      '92.1.12,18
 *      Written by Inkeon Lim
 */


#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "hanin.h"


static char *_strskipspace(const char *s);


long hstrtol(char *s, char **endptr, int radix, const char *prefix)
{
    char *ps, *tempptr;
    long num, sign = 1L;

    ps = _strskipspace(s);

    if (*ps == '+') ps++;
    else if (*ps == '-') ps++, sign *= -1;

    ps = _strskipspace(ps);

    ps = strskip(ps, prefix);

    ps = _strskipspace(ps);

    if (*ps == '+') ps++;
    else if (*ps == '-') ps++, sign *= -1;

    ps = _strskipspace(ps);

    if (radix == 10) {
        tempptr = ps;
        while (isdigit((byte)*tempptr) || *tempptr == ',')
            if (*tempptr == ',') strcpy(tempptr, tempptr + 1);
            else tempptr++;
    }

    num = strtol(ps, &tempptr, radix) * sign;

    if (ps == tempptr) {
        num = MAXLONG;
        *endptr = s;
    } else *endptr = tempptr;

    return num;
}

static char *_strskipspace(const char *s)
{
    while (isspace((byte)*s)) s++;

    return ((char *)s);
}
