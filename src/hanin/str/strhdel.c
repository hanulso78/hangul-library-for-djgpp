/*
 *      File STRHDEL.C
 *      Function strhdel
 *      '90.9.2
 *      '91.3.25
 *      Written by Inkeon Lim
 */


#include <string.h>

#include "hanin.h"


bool strhdel(byte *s, int pos)
{
    bool ishangul;

    ishangul = ishangul1st(s, pos);
    ishangul ? strndel(s, pos, 2) : strndel(s, pos, 1);
    return ishangul;
}
