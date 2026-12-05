/*
 *      File HSETCMAP.C
 *      Function hsetcolormap
 *      '91.8.26
 *      Written by Inkeon Lim
 */


#include "hancolor.h"


void hsetcolormap(int colornum, int value)
{
    if (colornum < 0 || colornum > MAXCOLORS) return;

    _colormap[colornum] = value;
}
