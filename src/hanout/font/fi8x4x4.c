/*
 *      File FI8X8X4.C
 *      Font Index Table for 8-Set Hangul (8x4x4 Set)
 *      '90.7.24
 *      '93.10.19
 *      '95.6.6
 *      Written by Inkeon Lim
 */


#include "hanfont.h"
#include "_hanfont.h"


/* Font index table */

const byte _fontindex8x4x4[3][2][MAXFONTINDEX + 1] = {
    {
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3, 3, 3, 1, 2, 4, 4, 4, 2, 1, 3, 0},
        {6, 5, 5, 5, 5, 5, 5, 5, 5, 6, 7, 7, 7, 6, 6, 7, 7, 7, 6, 6, 7, 5},
    }, {
        {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, NF, NF},
        {3, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 3, 3, 3, NF, NF},
    }, {
        {3, 0, 2, 0, 2, 1, 2, 1, 2, 3, 0, 2, 1, 3, 3, 1, 2, 1, 3, 3, 1, 1},
        {3, 0, 2, 0, 2, 1, 2, 1, 2, 3, 0, 2, 1, 3, 3, 1, 2, 1, 3, 3, 1, 1},
    }
};

/* Information on 8x4x4 set Hangul font */

haninfo_t _hinfo8x4x4 = {8, 4, 4, _fontindex8x4x4};
