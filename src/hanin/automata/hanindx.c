/*
 *      File HANINDX.C
 *      Function han_init, han_combine and han_isfixed
 *      '90.8.10-11,28-29, 9.2-4
 *      '91.3.23,25-28, 4.5, 6.10,22
 *      '94.12.6
 *      '95.4.28, 8.20,26
 *      Written by Inkeon Lim
 */


#include "extkey.h"
#include "hancode.h"
#include "hanin.h"
#include "_hanin.h"


/** Process Hangul index ***************************************************/

void han_init(han_t *han)
{
    han->initial = H1_FC;  /* Fill Code */
    han->medial  = H2_FC;
    han->final   = H3_FC;
}

void han_combine(byte *s, int pos, const han_t *han)
{
    codeidx_t codeidx;

    codeidx.kind = CODEKIND_HANGUL;
    codeidx.han = *han;
    _code->getcode(s + pos, s + pos + 1, &codeidx);
}

bool han_isfixed(const han_t *han)
{
    if (han->initial != H1_FC) return false;
    if (han->medial  != H2_FC) return false;
    if (han->final   != H3_FC) return false;
    else return true;
}
