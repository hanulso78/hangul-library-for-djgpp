/*
 *      File GETXCH.C
 *      Function getxch
 *      '90.8.10, 7.15
 *      '91.11.5
 *      '92.2.19
 *      '93.3.25, 7.13
 *      '95.9.16
 *      '96.1.5, 2.8
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


int getxch(void)
{
    xkey_t xkey;

    while (!keypressed()) ;

    getxkey(&xkey);

    return xkey.key;
}
