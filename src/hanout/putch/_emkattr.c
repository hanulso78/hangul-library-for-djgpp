/*
 *      File _EMKATTR.C
 *      Function _emakefontattr
 *      '95.5.29
 *      Written by Inkeon Lim
 */


#include "hanout.h"
#include "_hanout.h"


void _emakefontattr(byte *fontbuf)
{
    if (_CW->engattr.bold != NULL) _CW->engattr.bold(fontbuf);
    if (_CW->engattr.outline != NULL) _CW->engattr.outline(fontbuf);
    if (_CW->engattr.threed != NULL) _CW->engattr.threed(fontbuf);
    if (_CW->engattr.faint != NULL) _CW->engattr.faint(fontbuf);
    if (_CW->engattr.shadow != NULL) _CW->engattr.shadow(fontbuf);
    if (_CW->engattr.under != NULL) _CW->engattr.under(fontbuf);
    if (_CW->engattr.frame != NULL) _CW->engattr.frame(fontbuf);
    if (_CW->engattr.block != NULL) _CW->engattr.block(fontbuf);
    if (_CW->engattr.reverse != NULL) _CW->engattr.reverse(fontbuf);
}
