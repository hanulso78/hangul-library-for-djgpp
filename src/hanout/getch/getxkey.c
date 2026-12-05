/*
 *      File GETXKEY.C
 *      Function getxkey
 *      '90.8.10, 7.15
 *      '91.11.5
 *      '92.2.19
 *      '93.7.13
 *      '95.9.16
 *      '96.1.5-6, 2.7-8
 *      Written by Inkeon Lim
 */


#include "hanget.h"
#include "_hanout.h"


void (*_hookgetxkey)(xkey_t *xkey);  /* = NULL */


void getxkey(xkey_t *xkey)
{
    *xkey = _unbegotext;  /* These two lines must be close together */
    _unbegotext.key = 0;  /* because ungetxch can be called in ISR. */

    if (xkey->key == 0) {
        xkey->status = (_bioskey(2) & 0x0fff) | RAW_KEY;
        if (_bioskey(1) == 0) xkey->key = NUL;
        else {
            xkey->key = _bioskey(0);
            xkey->scan = xkey->key >> 8;
            if (xkey->key != -1) {  /* If not Ctrl-Break */
                if ((xkey->key & 0x00ff) == 0xe0)
                    xkey->status |= EXT_KEY, xkey->key &= 0xff00;
                if ((xkey->key & 0x00ff) != 0x00) xkey->key &= 0x00ff;
            }
        }
    }
    if (xkey->key != NUL) _lastkey = xkey->key, _lastxkey = *xkey;

    if (_hookgetxkey != NULL) _hookgetxkey(xkey);
}
