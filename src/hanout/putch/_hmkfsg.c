/*
 *      File _HMKFSG.C
 *      Function _hmakefontseg
 *      '95.5.29-30, 6.4-5,7,9
 *      '96.1.18
 *      Written by Inkeon Lim
 */


#include <string.h>
#include "extkey.h"
#include "hancode.h"
#include "hanout.h"
#include "_hanfont.h"
#include "_hanout.h"


int _hmakefontseg(byte *fontbuf, codeidx_t *codeidx, int fontsize)
{
    bool isnull = false;
    byte initial, medial, final;
    int group1, group2, group3;
    int size1, size2, size3;
    int set, tblindex, fontindex;
    byte far *hanfontp;
    comptbl_t far *comptbl;

    switch (codeidx->kind) {
    case CODEKIND_HANGUL:
        if (_CW->HAN == NULL) {
            isnull = true;
            break;
        }
        initial = codeidx->han.initial - H1_FC;
        medial = codeidx->han.medial - H2_FC;
        final = codeidx->han.final - H3_FC;
        comptbl = (comptbl_t far *)_CW->HAN->fontindex;
        group1 = comptbl->GroupTbl[INITIAL][initial];
        group2 = comptbl->GroupTbl[MEDIAL][medial];
        group3 = comptbl->GroupTbl[FINAL][final];
        size1 = comptbl->NGroup[INITIAL];
        size2 = comptbl->NGroup[MEDIAL];
        size3 = comptbl->NGroup[FINAL];
        tblindex = (group1 * size2 + group2) * size3 + group3;
        hanfontp = _CW->HAN->body;

        set = comptbl->CompTbl[tblindex];
        fontindex = comptbl->NFonts[INITIAL][initial];
        if (fontindex != -1)
            farmemcpy(fontbuf, hanfontp + (fontindex + set) * fontsize,
                      fontsize);
        else memset(fontbuf, 0x00, fontsize);

        set = comptbl->CompTbl[MEDIAL * size1 * size2 * size3 + tblindex];
        fontindex = comptbl->NFonts[MEDIAL][medial];
        if (fontindex != -1)
            farmemadd(fontbuf, hanfontp + (fontindex + set) * fontsize,
                      fontsize);

        set = comptbl->CompTbl[FINAL * size1 * size2 * size3 + tblindex];
        fontindex = comptbl->NFonts[FINAL][final];
        if (fontindex != -1)
            farmemadd(fontbuf, hanfontp + (fontindex + set) * fontsize,
                      fontsize);
        break;
    case CODEKIND_HANJA:
        if (__hputhanja != NULL)
            __hputhanja(fontbuf, codeidx->index, fontsize);
        else isnull = true;
        break;
    case CODEKIND_SPECIAL:
    case CODEKIND_TGSPECIAL:
        isnull = true;
        break;
    default:
        memset(fontbuf, 0x00, fontsize);
        return ERROR;
    }

    if (isnull) memset(fontbuf, 0x00, fontsize);

    return NOERROR;
}
