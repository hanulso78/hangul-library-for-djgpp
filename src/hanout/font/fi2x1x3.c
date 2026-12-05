/*
 *      File FI2X1X3.C
 *      Font Index Table for 2-Set Hangul (2x1x3 Set)
 *      '90.7.25
 *      '93.10.19
 *      '95.6.6
 *      Written by Inkeon Lim
 */


#include "hanfont.h"
#include "_hanfont.h"


/* Font index table */

const byte _fontindex2x1x3[3][2][MAXFONTINDEX + 1] = {
    {
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0},
    }, {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NF, NF},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NF, NF},
    }, {
        {2, 0, 1, 0, 1, 0, 1, 0, 1, 2, 0, 1, 0, 2, 2, 0, 1, 0, 2, 2, 0, 0},
        {2, 0, 1, 0, 1, 0, 1, 0, 1, 2, 0, 1, 0, 2, 2, 0, 1, 0, 2, 2, 0, 0},
    }
};

/* Information on 2x1x3 set Hangul font */

haninfo_t _hinfo2x1x3 = {2, 1, 3, _fontindex2x1x3};
