/*
 *      File POR24.C
 *      Structure _putORfont24
 *      '95.5.16,29
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hansw.h"
#include "hanwout.h"
#include "_hanout.h"


putfont_t _putORfont24 = {
    (void *)&_hputORfont24x24,
    (void *)&_hputORfont12x24,
    12, 24, 1, 1
};
