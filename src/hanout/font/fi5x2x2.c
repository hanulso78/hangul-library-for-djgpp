/*
 *      File FI5X2X2.C
 *      Font Index Table for 5-Set Hangul (5x2x2 Set)
 *      '95.6.3
 *      '95.6.6
 *      Written by Inkeon Lim
 */


#include "hanfont.h"
#include "_hanfont.h"


/* Font index table */

const byte _fontindex5x2x2[3][2][MAXFONTINDEX + 1] = {
    {
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 2, 2, 1, 1, 2, 2, 2, 1, 1, 2, 0},
        {3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 4, 4, 4, 3, 3, 4, 4, 4, 3, 3, 4, 0},
    }, {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NF, NF},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, NF, NF},
    }, {
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0},
    }
};

/* Information on 5x2x2 set Hangul font */

haninfo_t _hinfo5x2x2 = {5, 2, 2, _fontindex5x2x2};
