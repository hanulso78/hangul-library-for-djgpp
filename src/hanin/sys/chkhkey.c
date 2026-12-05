/*
 *      File CHKHKEY.C
 *      Check Hangul-English Toggle Key
 *      '92.9.11
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#include "hanin.h"


bool checkhankey(const xkey_t *xkey)
{
    int i, status = xkey->status & 0x0f;

    for (i = 0; i < MAXHANKEY; i++) {
        if (_hankey[i].key == 0x0000) break;
        if (xkey->key != _hankey[i].key) continue;
        if (status == NO_SHIFT && _hankey[i].status == NO_SHIFT)
            return true;
        if ((status & _hankey[i].status) != 0x00)
            return true;
    }

    return false;
}
