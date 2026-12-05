/*
 *      File L_SETPXY.C
 *      Function line_isinfield and line_calcurp
 *      '96.4.7
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "haninp.h"


bool line_isinfield(line_t *line, int px, int py)
{
    int left, top, right, bottom;

    left = line_getpx0(line);
    top = line_getpy0(line);
    right = left + line_getmax(line) * hgetcharspace() - 1;
    bottom = top + hgetlinespace() - 1;

    return (px >= left && px <= right && py >= top && py <= bottom);
}

int line_calcurp(line_t *line, int px)
{
    return ((px - line_getpx0(line)) / hgetcharspace());
}
