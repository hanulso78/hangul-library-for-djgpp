/*
 *      File MCHGSHAP.C
 *      Function mou_changeshape
 *      '92.1.9, 3.29
 *      Written by Inkeon Lim
 */


#include "hanmou.h"
#include "_hanmou.h"


int mou_changeshape(moucursor_t *moucursor)
{
    if (!_mouactive) return MOU_ERROR;

    moucursor = mou__findvalidcursor(moucursor);
    if (moucursor == NULL) return MOU_ERROR;

    if (moucursor->shape == NULL || moucursor->bitmask == NULL)
        return MOU_ERROR;

    mou_hide();

    _moucursor.shape = moucursor->shape;
    _moucursor.bitmask = moucursor->bitmask;

    mou_show();

    return MOU_NOERROR;
}
