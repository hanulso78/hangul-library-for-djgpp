/*
 *      File HTXTSIZE.C
 *      Function htextsize
 *      '91.8.28
 *      '92.1.25, 2.19, 5.10, 8.29
 *      '94.11.19
 *      '96.1.28
 *      Written by Inkeon Lim
 */


#include "hancolor.h"
#include "hancoord.h"
#include "hanerror.h"
#include "hanmode.h"
#include "hanout.h"
#include "_hanout.h"


long htextsize(int x1, int y1, int x2, int y2)
{
    int width, height;
    long imagesize;

    if (_calcrectsize(x1, y1, &x2, &y2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    width *= _CW->charspace;
    height *= _CW->linespace;

    switch (_hmaxcolor) {
    case MAXMONOCOLOR:
        imagesize = (((width + (BPB - 1L) * 2L) / BPB) * 1L) * height;
        break;
    case MAXLOCOLOR:
        imagesize = (((width + (BPB - 1L) * 2L) / BPB) * 4L) * height;
        break;
    case MAXMIDCOLOR:
        if (_hanmode >= HANXMODE320X200)
            imagesize = (((width + (4L - 1L) * 2L) / 4L) * 4L) * height;
        else imagesize = (width * 1L) * height;
        break;
    case MAXHICOLOR:
    case MAXHICOLOR16:
        if (_hmaxcolor24 == MAXTRUECOLOR) imagesize = (width * 3L) * height;
        else imagesize = (width * 2L) * height;
        break;
    default:
        return (_errorcode = ERR_OUTOFRANGE);
    }

    return (4 + 4 + imagesize);
}
