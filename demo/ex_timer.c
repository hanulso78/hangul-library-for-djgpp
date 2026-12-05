/* File EX_TIMER.C: An example of the timer interrupt */

/*
 *      DJGPP port: the handler is chained to the timer interrupt with the
 *      _go32_dpmi_... functions.  The wrapper of DJGPP switches to a stack
 *      of its own (_go32_interrupt_stack_size bytes), so the handler does
 *      not set up a stack as the original did, and the memory of the
 *      program is locked.  The time is read from the timer tick count of
 *      the BIOS, because DOS must not be called in an interrupt.
 *
 *      UTF-8 master of ex_timer.c (convert with src/tools/u2johab.py).
 */

#include <dos.h>
#include <stdio.h>
#include <time.h>
#include <crt0.h>
#include <dpmi.h>
#include <go32.h>
#include <sys/farptr.h>

#include "ascii.h"
#include "hanin.h"
#include "hanlib.h"
#include "hanmeq.h"
#include "hanmou.h"
#include "hansw.h"
#include "hanwout.h"
#include "hlvideo.h"

#define TIMER_ISR 0x08

/* The memory used by an interrupt handler must not be paged */

int _crt0_startup_flags = _CRT0_FLAG_LOCK_MEMORY;

window_t headerwin, timerwin;

static _go32_dpmi_seginfo oldvect, newvect;
static volatile unsigned cnt = 0, skipped = 0;

/* User timer interrupt serveice routine, alterable by user */

void user_timer_isr(void)
{
    long sec;

    /* You can ONLY use w... functions which are re-entrant.  */
    /* Note that h... functions, MOST DOS CALL or BIOS CALL   */
    /* cannot be allowed here because they are NOT re-entrant */

    sec = _farpeekl(_dos_ds, 0x46c) * 10L / 182L;  /* Since midnight */
    wprintfxy(&timerwin, 2, 1, " Ñe¸ ¯¡ˆb: %2ld:%02ld:%02ld",
              sec / 3600 % 24, sec / 60 % 60, sec % 60);

    wprintfxy(&timerwin, 30, 1, "·¥ÈáœóËa Ñ¡Â‰ ÒU®: %u", cnt++);

    wprintfxy(&timerwin, 60, 1, "ˆåášñ: %u", skipped);
}

/* Timer interrupt serveice routine, NOT ALTERABLE by user */
/* The old handler is called by the wrapper after this one */

void timer_isr(void)
{
    static bool inflag = false;

    /* Check if valid entry */

    if (_mouautohidden || _mouismoving || inflag || _hldevbusy) {
        skipped++;  /* Mouse is autohidden or moving, in service,  */
        return;     /* or the main program is drawing (DJGPP port) */
    }

    /* Entry code */

    inflag = true;  /* In-service flag */

    mou_freeze();  /* Freeze mouse not to move */

    _hsaveregs();  /* Save and initialize registers of the video adapter */
                   /* This function is non-reentrant                     */
                   /* so _mouismoving must be checked                    */

    /* Call the user timer interrupt service routine */

    user_timer_isr();

    /* Exit code */

    _hloadregs();  /* Load(restore) the registers of the video adapter */

    mou_melt();  /* Melt the mouse cursor so that it can move */

    inflag = false;
}

void main(void)
{
    int i, c;

    /* Do NOT use STDMODE or BGIMODE with HANDETECT,        */
    /* because this program does not run in EGA             */
    /* due to _hsaveregs function which does not run in EGA */

    inithanlib(FIXRESMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    if (hgraphresult() < NOERROR || hgetapheight() <= 350)
        puterr("This program does not run in MDA, CGA or EGA!", 1);

    /* Color mapping */

    for (i = 0; i <= MAXCOLORS; i++)
        hsetcolormap(i, (hgetmaxcolor() == MAXCOLORS) ? i : i / 15);

    /* Allow the autoscroll feature */

    hallowautoscroll(true);

    /* Initialize the Mouse Event Handler */

    mou_init(MOU_ARROW);

    /* Set output windows */

    hwindow(1, 3, 80, 24);
    hsetbkcolor(HMAGENTA);

    hsetwindow(&headerwin, 1, 1, 80, 2, HWHITE, HDARKGRAY, DEFWIN);
    wregisterhanfont(&headerwin, HAN212GD1);
    wregisterengfont(&headerwin, ENGMD3);

    hsetwindow(&timerwin, 1, 25, 80, 25, HYELLOW, HBLUE, DEFWIN);
    wregisterhanfont(&timerwin, HAN8GD1);

    /* Configure the screen */

    hclrscr();
    wclrscr(&headerwin);
    wclrscr(&timerwin);

    wprintf(&headerwin, "¹·ža“e ESC¡...\n");
    wprintf(&headerwin, "·¥ÈáœóËa ÀáŸ¡‹¡· ¯aÈ‚: %d bytes",
            _go32_interrupt_stack_size);

    /* Set the timer ISR */

    _go32_dpmi_get_protected_mode_interrupt_vector(TIMER_ISR, &oldvect);
    newvect.pm_offset = (unsigned long)timer_isr;
    newvect.pm_selector = _go32_my_cs();
    _go32_dpmi_chain_protected_mode_interrupt_vector(TIMER_ISR, &newvect);

    /* Show the mouse cursor */

    mou_show();

    /* Set attribute of the cursor */

    hsetbufcursor(FRAMECURSOR, FRAMECURSOR, DEFAULTCOLOR);

    /* Get key input with the hgetch fuction */

    while ((c = hgetch()) != ESC)
        if (c == '\r') hputch('\n');
        else hputch(c);

    /* Uninstall the timer ISR */

    _go32_dpmi_set_protected_mode_interrupt_vector(TIMER_ISR, &oldvect);

    /* Report the calls */

    hclrscr();
    hprintf("·¥ÈáœóËa ÀáŸ¡ ÒU®: %u\n", cnt);
    hprintf("ˆåášå ÒU®: %u\n", skipped);
    hprintf("\n´a¢ ‹i®Aa ’Ÿa­A¶a...");
    pause();
}
