/*
 *      File MCHGCURS.C
 *      Function mou_changecursor
 *      '92.1.9, 3.29, 11.12
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "hanmou.h"
#include "hanout.h"
#include "_hanmou.h"


int mou_changecursor(moucursor_t *moucursor)
{
    long size;
    void far *mouscrbuf;

    if (!_mouactive) return MOU_ERROR;

    moucursor = mou__findvalidcursor(moucursor);
    if (moucursor == NULL) return MOU_ERROR;

    if (moucursor->width <= 0 || moucursor->height <= 0
        || moucursor->hotspotx < 0 || moucursor->hotspotx >= moucursor->width
        || moucursor->hotspoty < 0 || moucursor->hotspoty >= moucursor->height
        || moucursor->shape == NULL || moucursor->bitmask == NULL)
        return MOU_ERROR;

    size = himagesize(0, 0, -moucursor->width, -moucursor->height);
    if (size < 0L) return MOU_ERROR;
    mouscrbuf = farmalloc(size);
    if (mouscrbuf == NULL) return MOU_ERROR;

    mou_hide();

    _moucursor = *moucursor;
    if (_mouscrbuf != NULL) farfree(_mouscrbuf);
    _mouscrbuf = mouscrbuf;

    mou_show();

    return MOU_NOERROR;
}
