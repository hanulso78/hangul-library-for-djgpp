/*
 *      File PCH16.C
 *      Structure _putch16
 *      '95.5.29
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanwout.h"
#include "_hanout.h"


putch_t _putch16 = {
    _hputch16x16,
    _eputch8x16,
};
