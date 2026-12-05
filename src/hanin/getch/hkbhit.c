/*
 *      File HKBHIT.C
 *      Function hkbhit
 *      '92.2.19
 *      '93.3.25, 7.17
 *      '95.9.1,6
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "hanin.h"
#include "hanout.h"
#include "_hanin.h"
#include "_hanout.h"


bool hkbhit(int mode)
{
    switch (mode) {
    case HKBHIT_BIOSKEY:
        return (_bioskey(1) != 0);
    case HKBHIT_UNGETXCH:
        return (_unbegotext.key != 0);
    case HKBHIT_GETXCH:
        return keypressed();
    case HKBHIT_HGETCH:
        if (_lastinput == NULL) return false;
        else return (_lastinput->keyfirst != _lastinput->keylast);
    case HKBHIT_DEFAULT:
    case HKBHIT_ALL:
        return (hkbhit(HKBHIT_GETXCH) || hkbhit(HKBHIT_HGETCH));
    default:
        return false;
    }
}
