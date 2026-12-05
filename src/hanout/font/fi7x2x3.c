/*
 *      File FI7X2X3.C
 *      Font Index Table for 7-Set Hangul (7x2x3 Set)
 *      '95.5.16,29, 6.6
 *      Written by Inkeon Lim
 */


#include "hanfont.h"
#include "_hanfont.h"


/* Font index table */

const byte _fontindex7x2x3[3][2][MAXFONTINDEX + 1] = {
    {
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3, 3, 3, 1, 2, 3, 3, 3, 2, 1, 3, 0},
        {5, 4, 4, 4, 4, 4, 4, 4, 4, 5, 6, 6, 6, 5, 5, 6, 6, 6, 5, 5, 6, 4},
    }, {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NF, NF},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, NF, NF},
    }, {
        {2, 0, 1, 0, 1, 1, 1, 1, 1, 2, 0, 1, 1, 2, 2, 1, 1, 1, 2, 2, 1, 1},
        {2, 0, 1, 0, 1, 1, 1, 1, 1, 2, 0, 1, 1, 2, 2, 1, 1, 1, 2, 2, 1, 1},
    }
};

/* Information on 7x2x3 set Hangul font */

haninfo_t _hinfo7x2x3 = {7, 2, 3, _fontindex7x2x3};
