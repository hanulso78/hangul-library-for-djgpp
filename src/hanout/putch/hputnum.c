/*
 *      File HPUTNUM.C
 *      Function hputnumdata
 *      '92.1.26
 *      '94.5.11
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "hanerror.h"
#include "hanout.h"
#include "_hanout.h"


int hputnumdata(const char *string, const char *picture)
{
    char *str;
    int fieldlen;

    if ((fieldlen = hchecknumpicture(NULL, picture)) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    str = malloc(fieldlen + 1);
    if (str == NULL) return (_errorcode = ERR_OUTOFMEM);

    if (_strcpyleftjustify(str, string, fieldlen) == ERROR
        || _numdatalign(str, picture) == ERROR) {
        free(str);
        return (_errorcode = ERR_OUTOFRANGE);
    }

    hputs(str);

    free(str);

    return NOERROR;
}
