/*
 *      File _EMKFSG.C
 *      Function _emakefontseg
 *      '95.5.30-31, 6.1,7,9
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#include "_hanfont.h"
#include "_hanout.h"


byte far *_emakefontseg(byte c, int fontsize)
{
    byte far *engfont;
    int startcode, endcode;
    segheader_t far *segheader;

    segheader = (segheader_t far *)_CW->ENG;
    startcode = segheader->StartCode;
    endcode = segheader->EndCode;

    if (_CW->ENG == NULL || c < startcode || c > endcode) return NULL;
    else {
        engfont = (byte far *)_CW->ENG + sizeof(segheader_t);
        engfont += (c - startcode) * fontsize;
        return engfont;
    }
}
