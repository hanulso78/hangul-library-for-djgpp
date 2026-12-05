/*
 *      File PORX16.C
 *      Structure _putORfontx16
 *      '93.5.6
 *      '95.5.16,29
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hansw.h"
#include "hanwout.h"
#include "_hanout.h"


putfont_t _putORfontx16 = {
    (void *)&_hputORfont16nx16m,
    (void *)&_hputORfont8nx16m,
    8, 16, 1, 1
};
