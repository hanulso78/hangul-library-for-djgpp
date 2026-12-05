/*
 *      File HSETPUTC.C
 *      Function hsetputch
 *      '95.5.29
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"


void hsetputch(putch_t *putch)
{
    _CW->hputchapxy = putch->hputchapxy;
    _CW->eputchapxy = putch->eputchapxy;
}
