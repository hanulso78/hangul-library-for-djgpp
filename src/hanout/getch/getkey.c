/*
 *      File GETKEY.C
 *      Function getkey
 *      '96.1.5, 2.8
 *      Written by Inkeon Lim
 */


#include "hanget.h"
#include "_hanout.h"


int getkey(void)
{
    xkey_t xkey;

    getxkey(&xkey);

    return xkey.key;
}
