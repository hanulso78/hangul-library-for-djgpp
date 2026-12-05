/*
 *      File PCH24FSG.C
 *      Structure _putch24_fsg
 *      '95.5.29, 6.9
 *      Written by Inkeon Lim
 */


#include "hanput.h"
#include "_hanout.h"


putch_t _putch24_fsg = {
    _hputch24x24_fsg,
    _eputch12x24_fsg,
};
