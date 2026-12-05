/*
 *      File LDENG.C
 *      Load English Font
 *      '90.7.23
 *      '91.4.22
 *      '92.5.10,23
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfont.h"
#include "_hanfont.h"


int loadengfont(int id, char *engfont)
{
    int handle;

    if (id < 0 || id >= _maxengfont || _ENGp != NULL && _ENGp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(engfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(handle) != ENGNUM * FS8X16)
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
