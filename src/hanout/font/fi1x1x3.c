/*
 *      File FI1X1X3.C
 *      Font Index Table for 1-Set Hangul (1x1x3 Set)
 *      '90.7.25
 *      '93.10.19
 *      '95.6.6
 *      Written by Inkeon Lim
 */


#include "hanfont.h"
#include "_hanfont.h"


/* Font index table */

const byte _fontindex1x1x3[3][2][MAXFONTINDEX + 1] = {
    {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    }, {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NF, NF},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NF, NF},
    }, {
        {2, 0, 1, 0, 1, 0, 1, 0, 1, 2, 0, 1, 0, 2, 2, 0, 1, 0, 2, 2, 0, 0},
        {2, 0, 1, 0, 1, 0, 1, 0, 1, 2, 0, 1, 0, 2, 2, 0, 1, 0, 2, 2, 0, 0},
    }
};

/* Information on 1x1x3 set Hangul font */

haninfo_t _hinfo1x1x3 = {1, 1, 3, _fontindex1x1x3};
