/*
 *      File HSETACOL.C
 *      Function hsetallcolormap
 *      '91.8.26
 *      '92.3.22
 *      '94.8.21, 11.14
 *      Written by Inkeon Lim
 */


#include "hancolor.h"


static int _stdcolormap[MAXCOLORS + 1] = {
    BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, LIGHTGRAY, DARKGRAY,
    LIGHTBLUE, LIGHTGREEN, LIGHTCYAN, LIGHTRED, LIGHTMAGENTA, YELLOW, WHITE,
};

static int _monocolormap[MAXCOLORS + 1] = {
    0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
};

static int _hicolormap[MAXCOLORS + 1] = {
    HIBLACK, HIBLUE, HIGREEN, HICYAN, HIRED, HIMAGENTA, HIBROWN, HILIGHTGRAY,
    HIDARKGRAY, HILIGHTBLUE, HILIGHTGREEN, HILIGHTCYAN, HILIGHTRED,
    HILIGHTMAGENTA, HIYELLOW, HIWHITE,
};

static int __hicolor16map[MAXCOLORS + 1] = {
    HIBLACK16, HIBLUE16, HIGREEN16, HICYAN16, HIRED16, HIMAGENTA16,
    HIBROWN16, HILIGHTGRAY16, HIDARKGRAY16, HILIGHTBLUE16, HILIGHTGREEN16,
    HILIGHTCYAN16, HILIGHTRED16, HILIGHTMAGENTA16, HIYELLOW16, HIWHITE16,
};

static int _truecolormap[MAXCOLORS + 1] = {
    ~BLACK, ~BLUE, ~GREEN, ~CYAN, ~RED, ~MAGENTA,
    ~BROWN, ~LIGHTGRAY, ~DARKGRAY, ~LIGHTBLUE, ~LIGHTGREEN,
    ~LIGHTCYAN, ~LIGHTRED, ~LIGHTMAGENTA, ~YELLOW, ~WHITE,
};


void hsetallcolormap(void)
{
    int *colormap, i;

    switch (_hmaxcolor) {
    case MAXMONOCOLOR:
        colormap = _monocolormap;
        break;
    case MAXLOCOLOR:
        colormap = _stdcolormap;
        break;
    case MAXMIDCOLOR:
        colormap = _stdcolormap;
        break;
    case MAXHICOLOR:
        if (_hmaxcolor24 == MAXTRUECOLOR) colormap = _truecolormap;
        else colormap = _hicolormap;
        break;
    case MAXHICOLOR16:
        colormap = __hicolor16map;
        break;
    default:
        return;
    }

    for (i = 0; i <= MAXCOLORS; i++) _colormap[i] = colormap[i];
}
