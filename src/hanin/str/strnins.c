/*
 *      File STRNINS.C
 *      Function strnins
 *      '90.8.29
 *      '91.3.23,25, 7.15
 *      Written by Inkeon Lim
 */


#include <string.h>

#include "hanin.h"


char *strnins(char *dest, int pos, const char *src, size_t n)
{
    int i, srclen, destlen;

    srclen = strlen(src);
    destlen = strlen(dest);
    if (srclen > n) srclen = n;
    for (i = destlen; i >= pos; i--) dest[i + srclen] = dest[i];
    memcpy(dest + pos, src, srclen);
    return (dest + destlen + srclen);
}
