/*
 *      File MLINKCUR.C
 *      Function mou_linkcursor
 *      '92.3.31
 *      Written by Inkeon Lim
 */


#include <stdarg.h>
#include "hanmou.h"


moucursor_t *mou_linkcursor(moucursor_t *firstcursor, ...)
{
    moucursor_t *moucursor;
    va_list ap;

    va_start(ap, firstcursor);

    moucursor = firstcursor;
    while (moucursor != NULL) {
        while (moucursor->nextcursor != NULL)
            moucursor = moucursor->nextcursor;
        moucursor = moucursor->nextcursor = va_arg(ap, moucursor_t *);
    }

    va_end(ap);

    return firstcursor;
}
