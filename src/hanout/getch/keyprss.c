/*
 *      File KEYPRSS.C
 *      Function keypressed
 *      '90.8.10
 *      '91.2.14, 7.15, 11.5
 *      '92.2.19
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#include "hanget.h"
#include "_hanout.h"


bool keypressed(void)
{
    return ((_bioskey(1) == 0 && _unbegotext.key == 0) ? false : true);
}
