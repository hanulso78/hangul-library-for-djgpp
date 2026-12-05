/*
 *      File PUT16.C
 *      Structure _putfont16
 *      '93.5.6
 *      '95.5.16,29, 6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hansw.h"
#include "hanwout.h"
#include "_hanout.h"


putfont_t _putfont16 = {
    (void *)&_hputfont16x16,
    (void *)&_hputfont8x16,
    8, 16, 1, 1
};
