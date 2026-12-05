/*
 *      File POR16.C
 *      Structure _putORfont16
 *      '93.5.6
 *      '95.5.16,29
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hansw.h"
#include "hanwout.h"
#include "_hanout.h"


putfont_t _putORfont16 = {
    (void *)&_hputORfont16x16,
    (void *)&_hputORfont8x16,
    8, 16, 1, 1
};
