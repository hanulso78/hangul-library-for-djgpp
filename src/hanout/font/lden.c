/*
 *      File LDEN.C
 *      Load English Font from Font Segment File
 *      '95.5.30-31, 6.3,5,7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfntsg.h"
#include "_hanfont.h"


int loadengfontseg(int id, char *hanfont)
{
    int handle;
    int fontsize;
    segheader_t segheader;

    if (id < 0 || id >= _maxengfont ||
        _ENGp != NULL && _ENGp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(hanfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    lseek(handle, SEGHEADERSIZE, SEEK_SET);

    if (_read(handle, &segheader, sizeof(segheader_t)) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_checkfontsize &&
        filelength(handle) != segheader.ByteSize + SEGHEADERSIZE)
        return (_errorcode = ERR_WRONGSIZE);

    if (segheader.Code != CODE_CONTIGUOUS)
        return (_errorcode = ERR_INVALIDHEADER);

    if (segheader.nChars < 1)
        return (_errorcode = ERR_INVALIDHEADER);

    fontsize = (segheader.Xsize + 7) / 8 * segheader.Ysize;
    if (fontsize != FS8X16 && fontsize != FS12X24)
        return (_errorcode = ERR_INVALIDHEADER);

    if (_ENGp == NULL) {
        _ENGp = calloc(_maxengfont, sizeof(*_ENGp));
        if (_ENGp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    _ENGp[id] = malloc((size_t)segheader.ByteSize);
    if (_ENGp[id] == NULL)
        return (releaseengfont(id), _errorcode = ERR_OUTOFMEM);

    lseek(handle, SEGHEADERSIZE, SEEK_SET);
    if (_read(handle, _ENGp[id], (size_t)segheader.ByteSize) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    return changeengfont(id);
}
