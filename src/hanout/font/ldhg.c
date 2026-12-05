/*
 *      File LDHG.C
 *      Load Hangul Font from Font Segment File
 *      '95.5.29-31, 6.3,5-7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hancoord.h"
#include "hanerror.h"
#include "hanfntsg.h"
#include "_hanfont.h"


int loadhanfontseg(int id, char *hanfont)
{
    byte *bufptr;
    int handle;
    int fontsize;
    int i, index, nfonts;
    short *nfontsp;
    segheader_t segheader;
    comptbl_t far *comptbl;

    if (id < 0 || id >= _maxhanfont ||
        _HANp != NULL && _HANp[id].header != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(hanfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    lseek(handle, SEGHEADERSIZE, SEEK_SET);

    if (_read(handle, &segheader, sizeof(segheader_t)) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_checkfontsize &&
        filelength(handle) != segheader.ByteSize + SEGHEADERSIZE)
        return (_errorcode = ERR_WRONGSIZE);

    if (segheader.Code != CODE_HANCOMB)
        return (_errorcode = ERR_INVALIDHEADER);

    if (segheader.nChars < INITIALNUM + MEDIALNUM + FINALNUM)
        return (_errorcode = ERR_INVALIDHEADER);

    fontsize = (segheader.Xsize + 7) / 8 * segheader.Ysize;
    if (fontsize != FS16X16 && fontsize != FS24X24)
        return (_errorcode = ERR_INVALIDHEADER);

    if (_HANp == NULL) {
        _HANp = calloc(_maxhanfont, sizeof(*_HANp));
        if (_HANp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    bufptr = malloc((size_t)segheader.ByteSize);
    if (bufptr == NULL) return (_errorcode = ERR_OUTOFMEM);

    lseek(handle, SEGHEADERSIZE, SEEK_SET);
    if (_read(handle, bufptr, (unsigned)segheader.ByteSize) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    comptbl = (comptbl_t far *)(bufptr + sizeof(segheader_t));
    for (i = 0, index = 0; i < MAXHANCHARS * 3; i++) {
        nfontsp = (short *)comptbl->NFonts + i;
        nfonts = *nfontsp;
        if (nfonts < 0)
            return (releasehanfont(id), _errorcode = ERR_INVALIDHEADER);
        else if (nfonts == 0) *nfontsp = -1;
        else {
            *nfontsp = index;
            index += nfonts;
        }
    }

    _HANp[id].header = bufptr;
    _HANp[id].body = bufptr + sizeof(segheader_t) + comptbl->ByteSize;
    _HANp[id].fontindex = (fontindex_t)comptbl;
    _HANp[id].initial = comptbl->NChars[0];
    _HANp[id].medial = comptbl->NChars[1];
    _HANp[id].final = comptbl->NChars[2];

    return changehanfont(id);
}
