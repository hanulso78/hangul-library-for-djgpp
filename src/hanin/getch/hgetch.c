/*
 *      File HGETCH.C
 *      Get Character
 *      '95.9.1-2,16
 *      '96.1.6, 2.8
 *      Written by Inkeon Lim
 */


#include "extkey.h"
#include "hanin.h"
#include "haninp.h"
#include "_hanin.h"


int hgetch(void)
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

    /* Get a character */

    do {
        getxkey(&xkey);
        inp_getch_c(&input, &xkey);
    } while (!inp_isinput(&input));

    /* Reset inflag */

    inflag = false;

    /* Return a 1-byte code */

    _charkind = inp_getkind(&input);

    return inp_getkey(&input);
}
