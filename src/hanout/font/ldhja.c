/*
 *      File LDHJA.C
 *      Load Hanja Font
 *      '92.5.13,23
 *      '95.6.3,7
 *      Written by Inkeon Lim
 */


#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfont.h"
#include "_hanfont.h"
#include "_hanout.h"


int loadhanjafont(char *hanjafont)
{
    if (_hanjahandle != ERROR) releasehanjafont();

    _hanjahandle = _open(hanjafont, O_RDONLY | O_BINARY);
    if (_hanjahandle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(_hanjahandle) != 4888L * FS16X16)
        return (_errorcode = ERR_WRONGSIZE);

    _hanjaheadersize = 0;
    __hputhanja = _hputhanja;

    return NOERROR;
}
