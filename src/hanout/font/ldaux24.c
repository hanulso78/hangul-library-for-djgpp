/*
 *      File LDAUX24.C
 *      Load 12x24 English Auxiliary Font
 *      '95.5.16,20,29-30, 6.3,7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfnt24.h"
#include "_hanfont.h"


int loadauxfont24(int id, char *auxfont)
{
    int handle;

    if (id < 0 || id >= _maxauxfont || _AUXp != NULL && _AUXp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(auxfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(handle) != AUXNUM * FS12X24)
        return (_errorcode = ERR_WRONGSIZE);

    if (_AUXp == NULL) {
        _AUXp = calloc(_maxauxfont, sizeof(*_AUXp));
        if (_AUXp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_AUXp[id] == NULL) {
        _AUXp[id] = malloc(AUXNUM * FS12X24);
        if (_AUXp[id] == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_read(handle, _AUXp[id], AUXNUM * FS12X24) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    return changeauxfont(id);
}
