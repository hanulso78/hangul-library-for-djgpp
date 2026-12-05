/*
 *      File _HMKATTR.C
 *      Function _hputch24x24seg
 *      '95.5.29
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


void _hmakefontattr(byte *fontbuf)
{
    if (_CW->hanattr.bold != NULL) _CW->hanattr.bold(fontbuf);
    if (_CW->hanattr.outline != NULL) _CW->hanattr.outline(fontbuf);
    if (_CW->hanattr.threed != NULL) _CW->hanattr.threed(fontbuf);
    if (_CW->hanattr.faint != NULL) _CW->hanattr.faint(fontbuf);
    if (_CW->hanattr.shadow != NULL) _CW->hanattr.shadow(fontbuf);
    if (_CW->hanattr.under != NULL) _CW->hanattr.under(fontbuf);
    if (_CW->hanattr.frame != NULL) _CW->hanattr.frame(fontbuf);
    if (_CW->hanattr.block != NULL) _CW->hanattr.block(fontbuf);
    if (_CW->hanattr.reverse != NULL) _CW->hanattr.reverse(fontbuf);
}
