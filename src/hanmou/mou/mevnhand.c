/*
 *      File MEVNHAND.C
 *      The mouse event handler
 *
 *      DJGPP port of MEVNHAND.ASM, which saved the registers and switched
 *      to the data segment of the program before it called mou_hookevn.
 *      Here the handler is called by moui_poll() from the main program.
 */


#include "hanmou.h"
#include "_hanmou.h"

void far mou_evnhandler(unsigned evn, unsigned btnstat, unsigned mouapx,
                        unsigned mouapy)
{
    mou_hookevn(evn, btnstat, mouapx, mouapy);
}
