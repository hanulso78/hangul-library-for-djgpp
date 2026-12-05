/*
 *      File HSETOUTM.C
 *      Function hsetoutputmode
 *      '90.7.20, 8.23
 *      '91.2.14, 7.12, 8.25
 *      '92.5.10,23-24
 *      '93.3.2, 5.6,25
 *      '95.5.16,29, 6.7
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanmode.h"
#include "hanout.h"
#include "_hanout.h"


void hsetoutputmode(putfont_t *mode)
{
    if (_hanmode == 0) return;

    _CW->hputfont = mode->hputfont;
    _CW->eputfont = mode->eputfont;
    _CW->charspace = mode->charspace;
    _CW->linespace = mode->linespace;
    _CW->xmag = mode->xmag;
    _CW->ymag = mode->ymag;
}
