/*
 *      File STRINS.C
 *      Function strins
 *      '90.8.29
 *      '91.3.23,25, 7.15
 *      Written by Inkeon Lim
 */


#include <string.h>

#include "hanin.h"


char *strins(char *dest, int pos, const char *src)
{
    int i, srclen, destlen;

    srclen = strlen(src);
    destlen = strlen(dest);
    for (i = destlen; i >= pos; i--) dest[i + srclen] = dest[i];
    memcpy(dest + pos, src, srclen);
    return (dest + destlen + srclen);
}
