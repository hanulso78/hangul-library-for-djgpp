/*
 *      File PCH24.C
 *      Structure _putch24
 *      '95.5.29
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


putch_t _putch24 = {
    _hputch24x24,
    _eputch12x24,
};
