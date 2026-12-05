/*
 *      File MREMVHID.C
 *      Function mou__sethidareapxy and mou_removehidarea
 *      '91.12.28-29
 *      '92.1.3
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "hanmou.h"
#include "_hanmou.h"


int mou__sethidareapxy(int px1, int py1, int px2, int py2)
{
    int index;

    if (_mouhidarea == NULL) {
        _mouhidarea = calloc(_moumaxhidarea, sizeof(*_mouhidarea));
        if (_mouhidarea == NULL) return MOU_ERROR;
    }

    for (index = 0; index < _moumaxhidarea; index++)
        if (!_mouhidarea[index].installed) {
            _mouhidarea[index].installed = true;
            _mouhidarea[index].px1 = px1;
            _mouhidarea[index].py1 = py1;
            _mouhidarea[index].px2 = px2;
            _mouhidarea[index].py2 = py2;
            break;
        }
    if (index == _moumaxhidarea) return MOU_ERROR;

    mou_freeze();
    if (mou_isshown() && !mou_isinhidarea()) {
        _mouinhidarea = mou__checkinhidarea(_moucurapx, _moucurapy,
                                            &_mouhidarea[index]);
        if (mou_isinhidarea()) mou__hide();
    }
    mou_melt();

    return index;
}

int mou_removehidarea(int index)
{
    if (!_mouactive) return MOU_ERROR;

    if (index < 0 || index >= _moumaxhidarea
        || !_mouhidarea[index].installed)
        return MOU_ERROR;

    _mouhidarea[index].installed = false;

    mou_freeze();
    if (mou_isshown() && mou_isinhidarea()) {
        _mouinhidarea = mou_checkinhidarea(_moucurapx, _moucurapy);
        if (!mou_isinhidarea()) mou__show(_moucurapx, _moucurapy);
    }
    mou_melt();

    return MOU_NOERROR;
}
