/*
 *      File MISHIDAR.C
 *      Function mou_ishidarea
 *      '92.3.29
 *      Written by Inkeon Lim
 */


#include "hanmou.h"
#include "_hanmou.h"


bool mou_ishidarea(int index)
{
    if (!_mouactive || index >= _moumaxhidarea) return false;

    return _mouhidarea[index].installed;
}
