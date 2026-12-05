/*
 *      File SHFTSTAT.C
 *      Function shiftstatus
 *      '90.8.10
 *      '91.2.14, 7.15, 11.5
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#include "hanget.h"


bool shiftstatus(int key)
{
    if (key == SHIFTSTATUS) return _bioskey(2);
    else return ((_bioskey(2) & key) ? true : false);
}
