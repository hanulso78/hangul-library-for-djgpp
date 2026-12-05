/*
 *      File REGHGR.C
 *      Function registerhgrfont
 *      '90.7.29
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanfont.h"


void registerhgrfont(hgrfont_t hgrfont)
{
    _CW->HGR = hgrfont;
}
