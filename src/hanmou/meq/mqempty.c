/*
 *      File MQEMPTY.C
 *      Function meq_isempty
 *      '92.1.9
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


bool meq_isempty(void)
{
    hl_idle();
    return (_meqcurpos == _meqlastpos);
}
