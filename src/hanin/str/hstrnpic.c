/*
 *      File HSTRNPIC.C
 *      Function hstrnumtopic
 *      '92.1.26
 *      '93.5.17
 *      Written by Inkeon Lim
 */


#include "hanerror.h"
#include "hanout.h"
#include "_hanout.h"


int hstrnumtopic(char *dest, const char *src, const char *picture)
{
    int fieldlen;

    if ((fieldlen = hchecknumpicture(dest, picture)) == ERROR
        || _strcpyleftjustify(dest, src, fieldlen) == ERROR
        || _numdatalign(dest, picture) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    return NOERROR;
}
