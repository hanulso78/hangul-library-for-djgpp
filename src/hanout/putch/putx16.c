/*
 *      File PUTX16.C
 *      Structure _putfontx16
 *      '93.5.6
 *      '95.5.16,29
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hansw.h"
#include "hanwout.h"
#include "_hanout.h"


putfont_t _putfontx16 = {
    &_hputfont16nx16m,
    &_hputfont8nx16m,
    8, 16, 1, 1
};
