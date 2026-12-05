/*
 *      File I_GETCH.C
 *      Get Character
 *      '95.9.1-2
 *      '96.1.6
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"
#include "_hanin.h"


void inp_getch_c(input_t *input, const xkey_t *xkey)
{
    inp_getxch_c(input, xkey);
    if (inp_getkey(input) == NUL) inp__resetkey(input);
}
