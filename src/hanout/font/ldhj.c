/*
 *      File LDHJ.C
 *      Load Hanja Font from Font Segment File
 *      '95.6.4-5
 *      Written by Inkeon Lim
 */


#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfntsg.h"
#include "_hanfont.h"
#include "_hanout.h"


int loadhanjafontseg(char *hanjafont)
{
    int handle;
    int fontsize;
    segheader_t segheader;

    if (_hanjahandle != ERROR) releasehanjafont();

    handle = _open(hanjafont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    lseek(handle, SEGHEADERSIZE, SEEK_SET);

    if (_read(handle, &segheader, sizeof(segheader_t)) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_checkfontsize &&
        filelength(handle) != segheader.ByteSize + SEGHEADERSIZE)
        return (_errorcode = ERR_WRONGSIZE);

    if (segheader.Code != CODE_CONTIGUOUS)
        return (_errorcode = ERR_INVALIDHEADER);

    if (segheader.nChars != 4888)
        return (_errorcode = ERR_INVALIDHEADER);

    fontsize = (segheader.Xsize + 7) / 8 * segheader.Ysize;
    if (fontsize != FS16X16 && fontsize != FS24X24)
        return (_errorcode = ERR_INVALIDHEADER);

    _hanjahandle = handle;
    _hanjaheadersize = SEGHEADERSIZE + sizeof(segheader_t);
    __hputhanja = _hputhanja;

    return NOERROR;
}
