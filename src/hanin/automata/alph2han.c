/*
 *      File ALPH2HAN.C
 *      Convert Alphabet to Hangul Index
 *      '91.1.14, 3.28, 7.15
 *      '95.9.5
 *      '96.1.5
 *      Written by Inkeon Lim
 *
 *      Ref: Phoenix Technologies Ltd., "System BIOS for IBM PCs,
 *           Compatibles, and EISA Computers" 2nd Ed., Addison-Wesley,
 *           1991.5, pages 119-123
 */


#include <ctype.h>

#include "extkey.h"
#include "hanin.h"
#include "_hanin.h"


/** Tables *****************************************************************/

const byte _alpha2hantbl2[0x60] = {
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
    0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
    0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
    /* When shift pressed */
    0x40,   H1_M,   H2_YU,  H1_C,   H1_O,   H1_DD,  H1_R,   H1_H,
    H2_O,   H2_YA,  H2_EO,  H2_A,   H2_I,   H2_EU,  H2_U,   H2_YAE,
    H2_YE,  H1_BB,  H1_GG,  H1_N,   H1_SS,  H2_YEO, H1_P,   H1_JJ,
    H1_T,   H2_YO,  H1_K,   0x5b,   0x5c,   0x5d,   0x5e,   0x5f,
    /* When shift not pressed */
    0x60,   H1_M,   H2_YU,  H1_C,   H1_O,   H1_D,   H1_R,   H1_H,
    H2_O,   H2_YA,  H2_EO,  H2_A,   H2_I,   H2_EU,  H2_U,   H2_AE,
    H2_E,   H1_B,   H1_G,   H1_N,   H1_S,   H2_YEO, H1_P,   H1_J,
    H1_T,   H2_YO,  H1_K,   0x7b,   0x7c,   0x7d,   0x7e,   0x7f,
};

const byte _alpha2hantbl389[0x60] = {
    0x20,   H3_H,   0x23,   H3_K,   H3_RP,  H3_RT,  0x37,   H1_T,
    0x39,   0x25,   0x38,   0x2b,   0x2c,   0x2a,   0x2e,   H2_O,
    0x29,   H3_B,   H3_SS,  H2_YO,  H2_YE,  H2_YU,  H2_YA,  0x28,
    H2_EUI, H2_U,   0x3a,   H1_B,   0x2c,   0x3d,   0x2e,   0x21,
    /* When shift pressed */
    H3_J,   H3_D,   0x3f,   H3_RM,  H3_RG,  H3_NJ,  H3_GG,  H3_GS,
    0x22,   0x35,   0x31,   0x32,   0x33,   0x30,   0x2d,   0x36,
    0x7e,   H3_P,   H3_RH,  H3_NH,  H3_RS,  0x34,   H3_RB,  H3_T,
    H3_BS,  0x27,   H3_C,   H1_K,   0x5c,   0x3b,   H2_YAE, 0x2f,
    /* When shift not pressed */
    0x5d,   H3_NG,  H2_U,   H2_E,   H2_I,   H2_YEO, H2_A,   H2_EU,
    H1_N,   H1_M,   H1_O,   H1_G,   H1_J,   H1_H,   H1_S,   H1_C,
    H1_P,   H3_S,   H2_AE,  H3_N,   H2_EO,  H1_D,   H2_O,   H3_R,
    H3_G,   H1_R,   H3_M,   0x7b,   0x40,   0x7d,   0x5b,   0x7f,
};

const byte _alpha2hantbl390[0x60] = {
    0x20,   H3_J,   0x22,   0x23,   0x24,   0x25,   0x26,   H1_T,
    0x28,   0x29,   0x2a,   0x2b,   0x2c,   0x2d,   0x2e,   H2_O,
    H1_K,   H3_H,   H3_SS,  H3_B,   H2_YO,  H2_YU,  H2_YA,  H2_YE,
    H2_EUI, H2_U,   0x3a,   H1_B,   0x32,   0x3d,   0x33,   0x3f,
    /* When shift pressed */
    0x40,   H3_D,   0x21,   H3_RM,  H3_RG,  H3_K,   H3_GG,  0x2f,
    0x27,   0x38,   0x34,   0x35,   0x36,   0x31,   0x30,   0x39,
    0x3e,   H3_P,   H2_YAE, H3_NH,  0x3b,   0x37,   H3_RH,  H3_T,
    H3_BS,  0x3c,   H3_C,   0x5b,   0x5c,   0x5d,   0x5e,   0x5f,
    /* When shift not pressed */
    0x60,   H3_NG,  H2_U,   H2_E,   H2_I,   H2_YEO, H2_A,   H2_EU,
    H1_N,   H1_M,   H1_O,   H1_G,   H1_J,   H1_H,   H1_S,   H1_C,
    H1_P,   H3_S,   H2_AE,  H3_N,   H2_EO,  H1_D,   H2_O,   H3_R,
    H3_G,   H1_R,   H3_M,   0x7b,   0x7c,   0x7d,   0x7e,   0x7f,
};

const byte *_alpha2hantbl = _alpha2hantbl2;


/** Convert alphabet to Hangul index ***************************************/

int alpha2han(int c)
{
    if (!_isprint(c)) return c;
    c = shiftstatus(SHIFT) ? toupper(c) : tolower(c);
    c = _alpha2hantbl[c - ' '];
    return c;
}

int alpha2xhan(const xkey_t *xkey)
{
    int c = xkey->key, scan = xkey->scan;

    if (!_isprint(c)) return c;
    c = (xkey->status & SHIFT) ? toupper(c) : tolower(c);
    if ((scan <= 0x3a && scan != 0x37) || scan == 0x56)
        c = _alpha2hantbl[c - ' '];

    return c;
}
