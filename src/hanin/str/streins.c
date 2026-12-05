/*
 *      File STREINS.C
 *      Function streins
 *      '90.9.2
 *      '91.3.23,25-26, 7.15
 *      Written by Inkeon Lim
 */


#include <string.h>

#include "hanin.h"


bool streins(byte *s, int pos, size_t n)
{
    bool istailcut = false;

    if (strlen(s) > n - 1)
        if (ishangul1st(s, n - 2)) {
            istailcut = true;
            s[n - 2] = '\0';
        } else s[n - 1] = '\0';
    strins(s, pos, " ");
    return istailcut;
}
