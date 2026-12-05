/*
 *      File GETHGR.C
 *      Function gethgrfont
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"


hgrfont_t gethgrfont(void)
{
    return _CW->HGR;
}
