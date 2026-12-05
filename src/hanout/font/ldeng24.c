/*
 *      File LDENG24.C
 *      Load 12x24 English Font
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfnt24.h"
#include "_hanfont.h"


int loadengfont24(int id, char *engfont)
{
    int handle;

    if (id < 0 || id >= _maxengfont || _ENGp != NULL && _ENGp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(engfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(handle) != ENGNUM * FS12X24)
        return (_errorcode = ERR_WRONGSIZE);

    if (_ENGp == NULL) {
        _ENGp = calloc(_maxengfont, sizeof(*_ENGp));
        if (_ENGp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_ENGp[id] == NULL) {
        _ENGp[id] = malloc(ENGNUM * FS8X16);
        if (_ENGp[id] == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_read(handle, _ENGp[id], ENGNUM * FS8X16) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    return changeengfont(id);
}
