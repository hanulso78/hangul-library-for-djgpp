/*
 *      File HSETHKEY.C
 *      Set Hangul-English Toggle Key
 *      '92.9.11
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#include "hanin.h"


int hsethankey(const xkey_t *xkey, int whence)
{
    int i;

    if (whence == HANKEY_NEW) {
        for (i = 0; i < MAXHANKEY; i++) {
            _hankey[i].key = 0x0000;
            _hankey[i].status = NO_SHIFT;
        }
        _hankey[0].key = xkey->key;
        _hankey[0].status = xkey->status;
    } else if (whence == HANKEY_ADD) {
        for (i = 0; i < MAXHANKEY; i++)
            if (_hankey[i].key == 0x0000) break;
        if (i == MAXHANKEY) return ERROR;
        _hankey[i].key = xkey->key;
        _hankey[i].status = xkey->status;
    }

    return NOERROR;
}
