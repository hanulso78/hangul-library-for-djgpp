/*
 *      File HWAITKEY.C
 *      Wait For A Key Input
 *      '91.10.9
 *      '94.12.7
 *      '95.8.26, 9.2,16
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"
#include "_hanin.h"


int hwaitkey(void)
{
    int c;
    input_t input;

    /* Set information */

    inp_init(&input);
    csr_setbuf(&input, _cursorbuf);

    /* Wait a key */

    do csr_show(&input, c = getkey());
    while (c == NUL);

    /* Return the key */

    return c;
}
