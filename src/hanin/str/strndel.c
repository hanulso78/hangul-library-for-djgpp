/*
 *      File STRNDEL.C
 *      Function strndel
 *      '90.8.29
 *      '91.3.23,25, 7.15, 8.4,10
 *      Written by Inkeon Lim
 */


#include <string.h>

#include "hanin.h"
#include "_hanin.h"


char _tailfillchar = '\0';


char *strndel(char *s, int pos, size_t n)
{
    int len;
    int size;

    if (n > 0) {
        s += pos;
        len = strlen(s);
        size = len - n;
        if (size > 0) memcpy(s, s + n, size);
        if (size >= 0) memset(s + size, _tailfillchar, n);
    }
    return (_tailfillchar ? s + len : s + len - n);
}
