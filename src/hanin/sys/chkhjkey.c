/*
 *      File CHKHJKEY.C
 *      Check Hanja Toggle Key
 *      '95.9.9-10
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#include "hanin.h"


bool checkhanjakey(const xkey_t *xkey)
{
    int i, status = xkey->status & 0x0f;

    for (i = 0; i < MAXHANKEY; i++) {
        if (_hanjakey[i].key == 0x0000) break;
        if (xkey->key != _hanjakey[i].key) continue;
        if (status == NO_SHIFT && _hanjakey[i].status == NO_SHIFT)
            return true;
        if ((status & _hanjakey[i].status) != 0x00)
            return true;
    }

    return false;
}
