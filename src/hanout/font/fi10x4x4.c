/*
 *      File FI10X4X4.C
 *      Font Index Table for 10-Set Hangul (10x4x4 Set)
 *      '90.7.24
 *      '93.10.19
 *      '95.6.6
 *      Written by Inkeon Lim
 */


#include "hanfont.h"
#include "_hanfont.h"


/* Font index table */

const byte _fontindex10x4x4[3][2][MAXFONTINDEX + 1] = {
    {
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3, 3, 3, 1, 2, 4, 4, 4, 2, 1, 3, 0},
        {6, 5, 5, 5, 5, 5, 5, 5, 5, 6, 8, 8, 8, 6, 7, 9, 9, 9, 7, 6, 9, 5},
    }, {
        {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, NF, NF},
        {3, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 3, 3, 3, NF, NF},
    }, {
        {3, 0, 2, 0, 2, 1, 2, 1, 2, 3, 0, 2, 1, 3, 3, 1, 2, 1, 3, 3, 1, 1},
        {3, 0, 2, 0, 2, 1, 2, 1, 2, 3, 0, 2, 1, 3, 3, 1, 2, 1, 3, 3, 1, 1},
    }
};

/* Information on 10x4x4 set Hangul font */

haninfo_t _hinfo10x4x4 = {10, 4, 4, _fontindex10x4x4};
