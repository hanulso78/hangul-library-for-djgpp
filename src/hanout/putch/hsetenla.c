/*
 *      File HSETENLA.C
 *      Function hsetenlarge
 *      '93.5.6
 *      '95.6.19
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


void hsetenlarge(int xmag, int ymag)
{
    if (xmag > 0) _CW->xmag = xmag, _CW->charspace = 8 * xmag;
    if (ymag > 0) _CW->ymag = ymag, _CW->linespace = 16 * ymag;
}
