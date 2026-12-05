/*
 *      File CHKERROR.C
 *      Function checkillegalfillcode
 *      '91.3.27-28, 4.8,14
 *      '95.8.20
 *      Written by Inkeon Lim
 */


#include "extkey.h"
#include "hanin.h"
#include "_hanin.h"


bool _allowmistyping = true;
void (*_hookmistyping)(void) = NULL;


bool han_checkillegalfillcode(const han_t *han0, const han_t *han1)
{
    if (han0->initial == H1_FC && han0->medial != H2_FC) return true;
    if (han0->medial == H2_FC && han0->final != H3_FC) return true;
    if (han1->initial == H1_FC && han1->medial != H2_FC) return true;
    if (han1->medial == H2_FC && han1->final != H3_FC) return true;
    if (!han_isfixed(han1) && han0->medial == H2_FC && han0->final == H3_FC)
        return true;

    return false;
}
