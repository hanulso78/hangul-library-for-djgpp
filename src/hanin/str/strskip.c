/*
 *      File STRSKIP.C
 *      Function strskip
 *      '91.12.7
 *      Written by Inkeon Lim
 */


#include "hanin.h"


char *strskip(const char *str, const char *substr)
{
    char *ps = (char *)str;

    if (substr == NULL) return ps;

    for (; *ps && *substr; ps++, substr++)
        if (*ps != *substr) break;

    return ((*substr) ? (char *)str : ps);
}
