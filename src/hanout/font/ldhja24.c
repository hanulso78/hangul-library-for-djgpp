/*
 *      File LDHJA24.C
 *      Load 24x24 Hanja Font
 *      '95.6.4,7
 *      Written by Inkeon Lim
 */


#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfnt24.h"
#include "_hanfont.h"
#include "_hanout.h"


int loadhanjafont24(char *hanjafont)
{
    if (_hanjahandle != ERROR) releasehanjafont();

    _hanjahandle = _open(hanjafont, O_RDONLY | O_BINARY);
    if (_hanjahandle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(_hanjahandle) != 4888L * FS24X24)
        return (_errorcode = ERR_WRONGSIZE);

    _hanjaheadersize = 0;
    __hputhanja = _hputhanja;

    return NOERROR;
}
