/*
 *      File HANVT100.C
 *      Simple Hangul VT-100 Terminal Emulator
 *      Written by Inkeon Lim
 *
 *      Support: C/C++
 *               KSSM/Iyagi extended KS fixed code
 *               Linked-in Iyagi 6.1 special fonts(ISPC, IKS)
 *               COM1~COM4, Modem autodetection
 *               No conflict with the mouse interrupt
 *
 *      User alterable parameters:
 *      comport   AUTODETECTMODEM -> Autodetect a modem
 *                COM1~COM4 -> Fix the serial port to the specified one
 *      bioscom   Parameters for the port can be changed(== 2400N81)
 *      MODEMINIT Modem initialization command(== "ATZ\r")
 *      BUFSIZE   The size of the communication buffer(== 0x4000)
 *      SCRWIDTH  The width of the screen area for communication(== 80)
 *      SCRHEIGHT The height of the screen area for communication(== 29)
 *
 *      DJGPP port: the interrupt handler is installed with the
 *      _go32_dpmi_... functions, and the memory is locked.
 */


#include <bios.h>
#include <ctype.h>
#include <dos.h>
#include <crt0.h>
#include <dpmi.h>
#include <go32.h>
#include <pc.h>
#include <mem.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ascii.h"
#include "extkey.h"
#include "hancode.h"
#include "hanin.h"
#include "hanlib.h"
#include "hanmeq.h"
#include "hanmou.h"
#include "hanwcord.h"
#include "hanwout.h"
#include "moui.h"

/* DJGPP: the memory used by an interrupt handler must not be paged */

int _crt0_startup_flags = _CRT0_FLAG_LOCK_MEMORY;


/** Macro constants ********************************************************/

/* RS-232C serial ports */

#define COM1 0
#define COM2 1
#define COM3 2
#define COM4 3

/* Base addresses of serial ports */

#define COM1BASE 0x03f8
#define COM2BASE 0x02f8
#define COM3BASE 0x03e8
#define COM4BASE 0x02e8

#define COMBASE (_combase[comport])

/* Registers, LCR_DLAB = 0 */

#define THR (COMBASE + 0)  /* Transmit Holding Register         */
#define RBR (COMBASE + 0)  /* Receive Buffer Register           */
#define IER (COMBASE + 1)  /* Interrupt Enable Register         */
#define IIR (COMBASE + 2)  /* Interrupt Identification Register */
#define LCR (COMBASE + 3)  /* Line Control Register             */
#define MCR (COMBASE + 4)  /* Modem Control Register            */
#define LSR (COMBASE + 5)  /* Line Status Register              */
#define MSR (COMBASE + 6)  /* Modem Status Register             */

/* Registers, LCR_DLAB = 1 */

#define DLL (COMBASE + 0)  /* Divisor Latch Least Register */
#define DLM (COMBASE + 1)  /* Divisor Latch Most Register  */

/* Bit definitions in LCR */

#define LCR_DATABIT 0x03  /* Data bit                 */
#define LCR_STOPBIT 0x04  /* Stop bit                 */
#define LCR_PARITY  0x18  /* Parity                   */
#define LCR_SP      0x20  /* Stick Parity             */
#define LCR_SB      0x40  /* Set Break                */
#define LCR_DLAB    0x80  /* Divisor Latch Access Bit */

/* Parameters to initialize the serial port */

#define DATABIT7   0x02  /* Data bit */
#define DATABIT8   0x03

#define STOPBIT1   0x00  /* Stop bit */
#define STOPBIT2   0x04

#define NOPARITY   0x00  /* Parity */
#define ODDPARITY  0x08
#define EVENPARITY 0x18

#define BAUD1200     0  /* Baud rate */
#define BAUD2400     1
#define BAUD4800     2
#define BAUD9600     3
#define BAUD14400    4
#define BAUD19200    5
#define BAUD28800    6
#define BAUD38400    7
#define BAUD57600    8
#define BAUD115200   9
#define N_BAUDRATES 10

/* 8259 PIC(Programmable Interrupt Controller) */

#define IMR  0x21  /* I/O address of OCW1(IMR) of 8259 PIC  */
#define OCW2 0x20  /* I/O address of OCW2 of 8259 PIC       */
                   /* OCW: Operation Command Word           */
                   /* IMR: Interrupt Mask Register          */

#define MASKON  0xe7  /* Mask IRQ3/IRQ4 on  -> IMR */
#define MASKOFF 0x18  /* Mask IRQ3/IRQ4 off -> IMR */

#define EOI 0x20  /* Non-specific End of Interrupt command -> OCW2 */

/* Interrupt Request Numbers */

#define IRQ3 0x0b  /* of COM2, COM4 */
#define IRQ4 0x0c  /* of COM1, COM3 */

#define IRQNUM (_irqnum[comport])

/* Miscellaneos */

#define SCRWIDTH 80
#define SCRHEIGHT 29

#define MODEMINIT "ATZ\r"  /* Modem initialization command */

#define AUTODETECTMODEM (-1)

#define BUFSIZE 0x4000  /* Size of comm buffer */

#define BUFFEREMPTY (-1)  /* Buffer empty */

#define MOUKEY 0x7fff  /* Virtual key code to indicate mouse button pressed */

/* Attribute-independent output windows */

#define SCRBUFWIN (&scrbufwin)
#define CODEWIN   (&codewin)
#define TEXTWIN   (&textwin)
#define STATWIN   (&statwin)


/** External variables *****************************************************/

/* Default settings, user alterable */

int comport = AUTODETECTMODEM;                  /* COM port      */
int baudrate = BAUD2400;                        /* Baud rate     */
int settings = DATABIT8 | STOPBIT1 | NOPARITY;  /* Line settings */

int _baudrates[N_BAUDRATES] = {96, 48, 24, 12, 8, 6, 4, 3, 2, 1};

/* Serial port definitions */

word _combase[] = {COM1BASE, COM2BASE, COM3BASE, COM4BASE};
int _irqnum[] = {IRQ4, IRQ3, IRQ4, IRQ3};

/* Communication I/O */

_go32_dpmi_seginfo oldvect, newvect;  /* Old and new interrupt vector */

byte commbuf[BUFSIZE];  /* Comm buffer */
int bufptr0, bufptr1;   /* Pointers to comm buffer */

byte scrbuf[SCRHEIGHT + 1][SCRWIDTH + 1];  /* Screen buffer */
int escstep = 0;

/* Attribute-independent output windows */

window_t scrbufwin, codewin, textwin, statwin;

/* Miscellaneous */

bool hgconvert = true;
bool debugmode = false;

int moupx, moupy;


/** Communication subroutines **********************************************/

void com_isr(void)
{
    bufptr1 %= BUFSIZE;
    commbuf[bufptr1++] = inportb(RBR);
    outportb(OCW2, EOI);
}

void com_init(int comport, int baudrate, int settings)
{
    /* Set line settings */

    outportb(LCR, settings & (LCR_DATABIT | LCR_STOPBIT | LCR_PARITY));

    /* Set baud rate */

    outportb(LCR, inportb(LCR) | LCR_DLAB);
    outportb(DLL, (byte)_baudrates[baudrate]);
    outportb(DLM, _baudrates[baudrate] >> 8);
    outportb(LCR, inportb(LCR) & ~LCR_DLAB);

    /* Initialize MCR and IER */

    outportb(MCR, 0x0b);
    outportb(IER, 0x01);

    /* Initialize the interrupt service routine */

    _go32_dpmi_get_protected_mode_interrupt_vector(IRQNUM, &oldvect);
    newvect.pm_offset = (unsigned long)com_isr;
    newvect.pm_selector = _go32_my_cs();
    _go32_dpmi_allocate_iret_wrapper(&newvect);
    _go32_dpmi_set_protected_mode_interrupt_vector(IRQNUM, &newvect);

    outportb(IMR, inportb(IMR) & MASKON);

    bufptr0 = bufptr1 = 0;
}

void com_close(void)
{
    outportb(MCR, 0x00);
    outportb(IER, 0x00);

    outportb(IMR, inportb(IMR) | MASKOFF);
    _go32_dpmi_set_protected_mode_interrupt_vector(IRQNUM, &oldvect);
    _go32_dpmi_free_iret_wrapper(&newvect);
}

int com_getc(void)
{
    if (bufptr0 == bufptr1) return BUFFEREMPTY;
    bufptr0 %= BUFSIZE;

    return commbuf[bufptr0++];
}

void com_putc(int c)
{
    while (!(inportb(LSR) & 0x20)) ;
    outportb(THR, c);
}

void com_puts(byte *s)
{
    while (*s) com_putc(*s++);
}

int com_printf(const byte *format, ...)
{
    byte buffer[1024];
    int cnt;
    va_list arglist;

    va_start(arglist, format);
    cnt = vsprintf(buffer, format, arglist);
    com_puts(buffer);
    va_end(arglist);

    return cnt;
}

void com_detect(void)
{
    byte buf[20];
    int i, rc;
    clock_t clock0;

    /* Autodetect a modem */

    if (comport == AUTODETECTMODEM)
        for (comport = COM1; comport <= COM4; comport++) {

            /* Check if the port is used by the mouse interrupt */

            if (moui_getirq() + 0x08 == _irqnum[comport]) continue;

            /* Send and receive a message to/from the port */

            com_init(comport, baudrate, settings);
            delay(10);
            com_puts("ATV0\r");
            clock0 = clock();
            while ((rc = com_getc()) == BUFFEREMPTY)
                if (clock() - clock0 > 2) break;  /* Wait for the 1st char */
            if (rc != BUFFEREMPTY) {
                clock0 = clock();
                while (clock() - clock0 < 5) ;
                /* Delay to receive the rest characters */
            }
            com_close();
            if (rc == BUFFEREMPTY) continue;

            /* Get a message from the port */

            buf[0] = rc;
            for (i = 1; i < sizeof(buf) - 1; i++)
                if ((rc = com_getc()) != BUFFEREMPTY) buf[i] = rc;
                else break;
            buf[i] = '\0';

            /* Check if a modem exists or not */

            if (strstr(buf, "\r0\r") != NULL) break;
            if (strstr(buf, "\n0") != NULL) break;  /* DJGPP port: also */
                                  /* the soft modem of DOSBox     */
        }

    comport %= 4;

    /* If the current port is used by the mouse interrupt, */
    /* select the next port.                               */

    if (moui_getirq() + 0x08 == _irqnum[comport])
        comport = (comport + 1) % 4;
}


/** Subroutines ************************************************************/

void hookhangulmodetoggle(bool hangulmode)
{
    if (hangulmode) {
        hsetundercursor(-1, -1, (hgetmaxcolor() == 1) ? HWHITE : HYELLOW);
        wputsxy(STATWIN, 2, 1, "–eãi");
    } else {
        hsetundercursor(-1, -1, (hgetmaxcolor() == 1) ? HWHITE : HLIGHTCYAN);
        wputsxy(STATWIN, 2, 1, "µw¢Ö");
    }
}

void hookputch(window_t *win, byte c, int apx, int apy)
{
    /* To update screen buffer only when the default output window */
    if (win != DEFWIN) return;

    scrbuf[apy2y(apy)][px2x(apx)] = c;
}

void hookscroll(wincoord_t *wc, window_t *win)
{
    /* To scroll only the default output window */
    if (wc != (wincoord_t *)win) return;
    if (win != DEFWIN) return;

    memcpy(scrbuf[0], scrbuf[1], sizeof(scrbuf) - sizeof(scrbuf[0]));
    memset(scrbuf[wgetmaxy(win)], ' ', sizeof(scrbuf[0]));
}

void execute_vt100(int cmd, int param1, int param2)
{
    int i;

    switch (cmd) {
    case 'A':
        if (param1 <= 0) param1 = 1;
        hgotoxy(hwherex(), hwherey() - param1);
        break;
    case 'B':
        if (param1 <= 0) param1 = 1;
        hgotoxy(hwherex(), hwherey() + param1);
        break;
    case 'C':
        if (param1 <= 0) param1 = 1;
        hgotoxy(hwherex() + param1, hwherey());
        break;
    case 'D':
        if (param1 <= 0) param1 = 1;
        hgotoxy(hwherex() - param1, hwherey());
        break;
    case 'H':
        if (param1 <= 0) param1 = 1;
        if (param2 <= 0) param2 = 1;
        hgotoxy(param2, param1);
        break;
    case 'K':
        if (param1 < 0) param1 = 0;
        switch (param1) {
        case 0:
            hallowautoscroll(false);
            for (i = hwherex(); i <= hgetmaxx(); i++)
                _eputchxy(i, hwherey(), ' ');
            hallowautoscroll(true);
            break;
        }
        break;
    case 'J':
        if (param1 < 0) param1 = 0;
        switch (param1) {
        case 2:
            hclrscr();
            memset(scrbuf, ' ', sizeof(scrbuf));
            break;
        }
        break;
    case 'm':
        if (param1 < 0) param1 = 0;
        switch (param1) {
        default:
        case 0:
            hnormattr();
            break;
        case 1:
            hsetbold(true);
            break;
        case 4:
            hsetunder(true);
            break;
        case 7:
            hsetreverse(true);
            break;
        }
    }
}

void process_vt100(int rc)
{
    static char param1[3 + 1], param2[3 + 1];
    static int param1ptr = 0, param2ptr = 0;

    switch (escstep) {
    case 0:
        if (rc == ESC) escstep++;
        break;
    case 1:
        if (rc == '[') escstep++;
        else escstep = 0;
        param2ptr = param1ptr = 0;
        break;
    case 2:
        if (isdigit(rc)) {
            if (param1ptr < 3) param1[param1ptr++] = rc;
            else escstep = 0;
            break;
        }
        escstep++;
        param1[param1ptr] = '\0';
    case 3:
        if (rc == ';') {
            escstep++;
            break;
        }
        escstep++;
    case 4:
        if (isdigit(rc)) {
            if (param2ptr < 3) param2[param2ptr++] = rc;
            else escstep = 0;
            break;
        }
        escstep++;
        param2[param2ptr] = '\0';
    case 5:
        escstep = 0;
        if (!isalpha(rc)) break;
        execute_vt100(rc, (param1ptr == 0) ? -1 : atoi(param1),
                      (param2ptr == 0) ? -1 : atoi(param2));
    }
}

void config_screen(bool debugmode)
{
    int x;

    /* Set output windows and a mouse window */

    hallowautoscroll(true);

    if (debugmode) {
        hwindow(1, 1, 80, hgetmaxay() - 6);
        mou_setwindow(1, 1, 80, hgetmaxay() - 6);
        hsetwindow(SCRBUFWIN,  1, hgetmaxay() - 5, 80, hgetmaxay() - 5,
                   HWHITE, HBLACK, DEFWIN);
        wclrscr(SCRBUFWIN);
        wallowautoscroll(SCRBUFWIN, false);
        hsetwindow(CODEWIN, 1, hgetmaxay() - 4, 80, hgetmaxay() - 3,
                   HWHITE, HDARKGRAY, DEFWIN);
        wclrscr(CODEWIN);
        hsetwindow(TEXTWIN, 1, hgetmaxay() - 2, 80, hgetmaxay() - 1,
                   HWHITE, HLIGHTGRAY, DEFWIN);
        wclrscr(TEXTWIN);
    } else {
        hwindow(1, 1, 80, hgetmaxay() - 1);
        mou_setwindow(1, 1, 80, hgetmaxay() - 1);
    }
    hsetwindow(STATWIN, 1, hgetmaxay(), 80, hgetmaxay(), HMAGENTA, HWHITE,
               DEFWIN);
    wsetreverse(STATWIN, true);
    wregisterhanfont(STATWIN, HAN8GD1);
    wallowautoscroll(STATWIN, false);
    for (x = 1; x <= hgetmaxx(); x++) wputch(STATWIN, ' ');

    hsetbkcolor(HBLUE);
    hclrscr();
    memset(scrbuf, ' ', sizeof(scrbuf));

    /* Print status */

    hookhangulmodetoggle(_hangulmode);
    wprintfxy(STATWIN, 8, 1, hgconvert ? "µ≈¨˜—w" : "π°–s—w");
    wprintfxy(STATWIN, 16, 1, "COM%d-%ldN81  ", comport + 1,
              115200L / _baudrates[baudrate]);
    wprintfxy(STATWIN, 32, 1, "BS %s", _clearblank ? "ON " : "OFF");
    wprintfxy(STATWIN, 71, 1, "DEBUG %s", debugmode ? "ON " : "OFF");
}

void debug_code(int rc)
{
    /* Window for screen buffer */

    _noctrlcode = true;
    wputsnxy(SCRBUFWIN, 1, 1, 80, &scrbuf[hwherey()][1]);
    _noctrlcode = false;

    /* Window for hex codes */

    wprintf(CODEWIN, "%02X ", (uchar)rc);

    /* Window for character codes */

    _noctrlcode = true;
    weputch(TEXTWIN, rc);
    _noctrlcode = false;
}

void process_ctrlkey(int c)
{
    switch (c) {
    case ALT_B:
        _clearblank = (bool)!_clearblank;
        wprintfxy(STATWIN, 32, 1, "BS %s", _clearblank ? "ON " : "OFF");
        break;
    case ALT_C:
        if (moui_getirq() + 0x08 == _irqnum[++comport % 4])
            comport++;  /* To avoid the conflict with the mouse interrupt */
        comport %= 4;
        com_close();
        com_init(comport, baudrate, settings);
        com_puts(MODEMINIT);
        wprintfxy(STATWIN, 16, 1, "COM%d", comport + 1);
        break;
    case ALT_K:
        hgconvert = (bool)!hgconvert;
        wprintfxy(STATWIN, 8, 1, hgconvert ? "µ≈¨˜—w" : "π°–s—w");
        break;
    case ALT_R:
        com_close();
        baudrate = (baudrate + 1) % N_BAUDRATES;
        com_init(comport, baudrate, settings);
        wprintfxy(STATWIN, 16, 1, "COM%d-%ldN81  ", comport + 1,
                  115200L / _baudrates[baudrate]);
        break;
    case SHIFT_TAB:
        debugmode = (bool)!debugmode;
        config_screen(debugmode);
        break;
    case UPARROW:
        com_puts("\x1b[A");
        break;
    case DOWNARROW:
        com_puts("\x1b[B");
        break;
    case RIGHTARROW:
        com_puts("\x1b[C");
        break;
    case LEFTARROW:
        com_puts("\x1b[D");
        break;
    case MOUKEY:
        com_printf("\x1b[%d;%dH", py2y(moupy), px2x(moupx));
        break;
    }
}

void hookhwaitkey(void)
{
    static bool han1st = false;
    static byte hg[3];
    int rc;
    mouevnque_t *mouevn;

    while ((rc = com_getc()) != BUFFEREMPTY)
        if (han1st) {  /* If 2nd byte of Hangul code */
            hg[1] = rc;
            han1st = false;

            if (hgconvert)
                code_cnvtcs(CODE_KSSM, CODE_IYGKS, hg, hg[0], hg[1]);

            hremovecursor();
            if (hwherex() == hgetmaxx()) hputch(' ');
            hputch(hg[0]);
            hputch(hg[1]);
            hrestartcursor();

            if (debugmode) debug_code(hg[0]);
            if (debugmode) debug_code(hg[1]);
        } else if ((uchar)rc >= (uchar)0x80) {  /* If the 1st byte */
            hg[0] = rc;
            han1st = true;
        } else {
            hremovecursor();
            if (rc == BS && hwherex() == 1) ;  /* For line break */
            else if (rc == ESC || escstep > 0) process_vt100(rc);
            else hputch(rc);
            hrestartcursor();

            if (debugmode) debug_code(rc);
        }

    if (meq_findevn(EVN_LDOWN) >= 0) {
        meq_skiptoevn(EVN_LDOWN);
        mouevn = meq_getevn();
        if (meq_isldownevn(mouevn)) {
            moupx = meq_getpx(mouevn);
            moupy = meq_getpy(mouevn);
            ungetxch(MOUKEY);
        }
    }
}

/** Main routine ***********************************************************/

void main_loop(void)
{
    static byte hg[3];
    int c;

    hclearkeybuf();  /* Clear internal key buffer of hgetch if any */

    while ((c = hgetch()) != ALT_X)
        if (c >= 0x100) process_ctrlkey(c);  /* For control key */
        else if ((uchar)c >= (uchar)0x80) {  /* For Hangul */
            hg[0] = c, hg[1] = hgetch();
            if (hgconvert)
                code_cnvtcs(CODE_IYGKS, CODE_KSSM, hg, hg[0], hg[1]);
            com_puts(hg);
        } else if (c == BS && hwherex() == 1) ;  /* For line break */
        else {
            com_putc(c);  /* For ASCII */
            if (c == BS && ishangul1st(&scrbuf[hwherey()][0], hwherex() - 2))
                com_putc(BS);  /* For backspace */
        }
}

int main(void)
{
    int i;

    /* Initialize the library, Standard Mode, Autodetecting */

    inithanlib(STDMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program does not run in MDA or CGA!", 1);

    /* Register and load fonts */

    registeregrfont(EGR1);
    registerhgrfont(ISPC);  /* TG Special Fonts of Iyagi 6.1 */
    registerkssfont(IKS);   /* KS Special Fonts of Iyagi 6.1 */

    loadhanjafont("hanja.fnt");

    /* Color mapping */

    for (i = 0; i <= MAXCOLORS; i++)
        hsetcolormap(i, (hgetmaxcolor() == MAXCOLORS) ? i : i / 15);

    /* Initialize the Mouse Event Queue */

    meq_init(MOU_ARROW);

    /* Set options */

    _hangulmode = false;
    /* English mode at start */
    _islinefeednewline = true;
    /* LF is converted to CR/LF pair */
    _clearblank = false;
    /* Let Ctrl-H(BS) not delete left char, VT100 default */

    /* Autodetect a modem, must be called after initializing mouse */
    /* and before setting _hookhwaitkey                            */

    com_detect();

    /* Set hook vectors */

    _hookhangulmodetoggle = hookhangulmodetoggle;
    _hookhwaitkey = hookhwaitkey;

    _hookputch = hookputch;    /* Used to update screen buffer */
    _hookscroll = hookscroll;

    /* Set the cursor mode to 'direct underline' and its color to yellow */

    hsetcursormode(CM_DIRECTUNDER);
    hsetundercursor(-1, -1, HYELLOW);

    /* Configure screen */

    config_screen(debugmode);

    /* Show the mouse cursor */

    mou_show();

    /* Print title and key usage */

    registerhanfont(HAN8GD1);
    hprintf(">>> àe∑° –eãi VT-100 îe†iã° µA£IùA∑°»· <<<\r\n\n");
    hprintf("—¡¨iŒa ãiÆA £π †a∂ÅØa §·Àe: ƒ·¨· ∑°ï∑\r\n");
    hprintf("<Alt-X>:     π∑ûa\r\n");
    hprintf("<Alt-C>:     …∑Ø• Õ°Àa ∏Â—≈(COM1~4)\r\n");
    hprintf("<Alt-R>:     …∑Ø• ≠¢ï° ∏Â—≈(1200->115200)\r\n");
    hprintf("<Alt-K>:     –eãi ≈°óa ∏Â—≈(π°–s—w/µ≈¨˜—w)\r\n");
    hprintf("<Shift-Tab>: ó°§·ãa °°óa ∏Â—≈\r\n");
    hprintf("∏Â—¡àÈã°:    ATDT01410‘˙(∏Â∏aØ¢), ATDP01410‘˙(ã°âÅØ¢)\r\n\n");
    registerhanfont(DEFHANFONT);

    /* Initialize the serial port and the modem */

    com_init(comport, baudrate, settings);
    delay(1);
    com_puts(MODEMINIT);

    /* Call the main loop */

    main_loop();

    /* Close the serial port */

    com_close();

    return EXIT_SUCCESS;
}
