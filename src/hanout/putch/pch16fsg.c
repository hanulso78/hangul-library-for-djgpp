/*
 *      File PCH16FSG.C
 *      Structure _putch16_fsg
 *      '95.5.29, 6.9
 *      Written by Inkeon Lim
 */


#include "hanput.h"
#include "_hanout.h"


putch_t _putch16_fsg = {
    _hputch16x16_fsg,
    _eputch8x16_fsg,
};
