/*
 *      File HCLRKEY.C
 *      Function hsetclearkeybuf
 *      '95.8.25-26, 9.2,6
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"
#include "_hanin.h"


void hclearkeybuf(void)
{
    if (_lastinput != NULL)
        inp_init(_lastinput);
}
