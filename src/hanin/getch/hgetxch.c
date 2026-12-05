/*
 *      File HGETXCH.C
 *      Get Character
 *      '93.5.25,31, 6.1,20-21, 12.13
 *      '94.12.7,17
 *      '95.1.2,14, 4.15-16,30, 8.20,25-26, 9.1-2,16
 *      '96.1.6, 2.8
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "extkey.h"
#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"


int hgetxch(void)
{
    static bool inflag;  /* = false */
    static input_t input = {
        {NUL, 0, 0}, ASCII, {NUL, 0, 0}, ASCII, {H1_FC, H2_FC, H3_FC},
    };
    xkey_t xkey;

    /* Prohibit reentrance */

    if (inflag) return ERROR;
    else inflag = true;

    /* Set information */

    csr_setbuf(&input, _cursorbuf);

    /* Get a key */

    do {
        getxkey(&xkey);
        inp_getxch_c(&input, &xkey);
    } while (!inp_isinput(&input));

    /* Reset inflag */

    inflag = false;

    /* Return a 1-byte code */

    _charkind = inp_getkind(&input);

    return inp_getkey(&input);
}
