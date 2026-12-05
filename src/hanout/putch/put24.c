/*
 *      File PUT24.C
 *      Structure _putfont24
 *      '95.5.16,29, 6.7
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hansw.h"
#include "hanwout.h"
#include "_hanout.h"


putfont_t _putfont24 = {
    (void *)&_hputfont24x24,
    (void *)&_hputfont12x24,
    12, 24, 1, 1
};
