/*
 *      File HGRESULT.C
 *      Function hgraphresult
 *      '91.4.27, 8.18
 *      '93.7.25
 *      Written by Inkeon Lim
 */


#include "hanerror.h"


int hgraphresult(void)
{
    int errorcode;

    errorcode = _errorcode;
    _errorcode = NOERROR;

    return errorcode;
}
