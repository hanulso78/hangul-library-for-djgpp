/*
 *      File STRCUTTL.C
 *      Function strcuttail
 *      '91.1.25, 3.25-26
 *      '94.12.14
 *      Written by Inkeon Lim
 */


#include <string.h>

#include "hanin.h"


bool _cuttail = true;


char *strcuttail(char *s)
{
    char *ps;

    ps = strchr(s, '\0');
    while (--ps >= s && *ps == ' ') *ps = '\0';
    return (++ps);
}
