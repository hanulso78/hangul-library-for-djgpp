/*
 *      File REGHAN.C
 *      Function registerhanfont
 *      '90.7.29
 *      '91.7.10,15, 11.23
 *      '92.5.10
 *      '95.6.4-7
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"
#include "_hanfont.h"


void registerhanfont(hanfont_t hanfont)
{
    comptbl_t far *comptbl;

    if (hanfont != NULL && hanfont->body == NULL) {
        comptbl = (comptbl_t far *)((byte far *)hanfont->header +
                                    sizeof(segheader_t));
        hanfont->body = (byte far *)hanfont->header + sizeof(segheader_t) +
                         comptbl->ByteSize;
        hanfont->fontindex = (fontindex_t)comptbl;
        hanfont->initial = comptbl->NChars[0];
        hanfont->medial = comptbl->NChars[1];
        hanfont->final = comptbl->NChars[2];
    }

    _CW->HAN = hanfont;
}
