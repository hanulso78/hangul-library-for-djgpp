/*
 *      File HSETTPAD.C
 *      Function hsettinypad
 *      '91.8.1-2
 *      Written by Inkeon Lim
 */


#include <string.h>

#include "hanerror.h"
#include "hanin.h"
#include "hanout.h"
#include "_hanout.h"


int hsettinypad(tpadinfo_t *tpadinfo, byte *buffer, bool init, bool refresh,
                int x1, int y1, int x2, int y2)
{
    int i;
    int width, height;

    if (_calcrectsize(x1, y1, &x2, &y2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    tpadinfo->buffer = buffer;
    tpadinfo->refresh = refresh;
    tpadinfo->x1 = x1, tpadinfo->y1 = y1;
    tpadinfo->width = width, tpadinfo->height = height;
    tpadinfo->curx = tpadinfo->cury = 1;

    if (init)
        for (i = 0; i < height; i++) {
            memset(tpadinfo->buffer + i * (width + 1), ' ', width);
            *(tpadinfo->buffer + i * (width + 1) + width) = '\0';
        }

    return NOERROR;
}
