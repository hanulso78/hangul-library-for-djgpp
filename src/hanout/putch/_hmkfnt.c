/*
 *      File _HMKFNT.C
 *      Function _hmakefont
 *      '95.4.28-29, 5.29-30, 6.5,7
 *      '96.1.18
 *      Written by Inkeon Lim
 */


#include <string.h>
#include "extkey.h"
#include "hancode.h"
#include "hanfont.h"
#include "hanout.h"
#include "_hanout.h"


int _hmakefont(byte *fontbuf, codeidx_t *codeidx, int fontsize)
{
    bool isnull = false;
    bool hasfinal;
    byte initial, medial, final;
    int set, index0, index;
    fontindex_t fontindex;
    byte far *fontbody;

    switch (codeidx->kind) {
    case CODEKIND_HANGUL:
        if (_CW->HAN == NULL) {
            isnull = true;
            break;
        }
        initial = codeidx->han.initial - H1_FC;
        medial = codeidx->han.medial - H2_FC;
        final = codeidx->han.final - H3_FC;
        hasfinal = final != FC;
        fontindex = _CW->HAN->fontindex;
        fontbody = (byte far *)_CW->HAN->body;
        index0 = 0;
        if (initial != FC) {
            set = fontindex[INITIAL][hasfinal][medial];
            index = set * INITIALNUM + initial - 1;
            farmemcpy(fontbuf, fontbody + (index0 + index) * fontsize,
                      fontsize);
        } else memset(fontbuf, 0x00, fontsize);  /* clear buffer */
        index0 += _CW->HAN->initial * INITIALNUM;
        if (medial != FC) {
            set = fontindex[MEDIAL][hasfinal][initial];
            index = set * MEDIALNUM + medial - 1;
            farmemadd(fontbuf, fontbody + (index0 + index) * fontsize,
                      fontsize);
        }
        index0 += _CW->HAN->medial * MEDIALNUM;
        if (final != FC) {
            set = fontindex[FINAL][hasfinal][medial];
            index = set * FINALNUM + final - 1;
            farmemadd(fontbuf, fontbody + (index0 + index) * fontsize,
                      fontsize);
        }
        break;
    case CODEKIND_HANJA:
        if (__hputhanja == NULL) isnull = true;
        else __hputhanja(fontbuf, codeidx->index, fontsize);
        break;
    case CODEKIND_SPECIAL:
        if (_CW->KSS == NULL) isnull = true;
        else farmemcpy(fontbuf, (byte far *)_CW->KSS +
                       codeidx->index * fontsize, fontsize);
        break;
    case CODEKIND_TGSPECIAL:
        if (_CW->HGR == NULL) isnull = true;
        else farmemcpy(fontbuf, (byte far *)_CW->HGR +
                       codeidx->index * fontsize, fontsize);
        break;
    default:
        memset(fontbuf, 0x00, fontsize);
        return ERROR;
    }

    if (isnull) memset(fontbuf, 0x00, fontsize);

    return NOERROR;
}
