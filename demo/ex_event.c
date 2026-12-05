/* File EX_EVENT.C: An example of line_... functions with mouse support */

#include <string.h>

#include "ascii.h"
#include "extkey.h"
#include "hancolor.h"
#include "hanin.h"
#include "haninp.h"
#include "hanlib.h"
#include "hanmeq.h"
#include "hanmou.h"

#define MAXLEN     40
#define FIELDLEN   25
#define MOUSEMACRO "ÐeœaÏa¡"

typedef enum {INPDEV_NONE, INPDEV_KEY, INPDEV_MOUSE} inpdev_t;

typedef struct {
    inpdev_t inpdev;
    xkey_t xkey;
    moubtnstat_t moubtn;
    int moupx, moupy;
} evn_t;

#define evn_getinpdev(evn) ((evn)->inpdev)
#define evn_getxkey(evn) (&(evn)->xkey)
#define evn_setxkey(evn, key) xkey_set(&(evn)->xkey, key)
#define evn_getmoubtn(evn) ((evn)->moubtn)
#define evn_getmoupx(evn) ((evn)->moupx)
#define evn_getmoupy(evn) ((evn)->moupy)
#define evn_islbtn(evn) (mou__isldown(evn_getmoubtn(evn)))
#define evn_isrbtn(evn) (mou__isrdown(evn_getmoubtn(evn)))

void evn_get(evn_t *evn)
{
    mouevnque_t *mouevn;

    /* Initialize the event */

    evn->inpdev = INPDEV_NONE;
    xkey_set(&evn->xkey, NUL);
    evn->moubtn = BTN_NONE;
    evn->moupx = evn->moupy = 0;

    /* Check the mouse event queue first */

    mouevn = meq_getevn();

    /* Check a key event if no mouse event */

    if (mouevn == NULL) {
        getxkey(&evn->xkey);
        if (xkey_isinput(&evn->xkey)) evn->inpdev = INPDEV_KEY;
        return;
    }

    /* Check if the left mouse button was pressed */

    if (meq_isldownevn(mouevn)) {
        evn->inpdev = INPDEV_MOUSE;
        evn->moubtn = BTN_L;
        evn->moupx = meq_getpx(mouevn);
        evn->moupy = meq_getpy(mouevn);
        return;
    }

    /* Check if the right mouse button was pressed */

    if (meq_isrdownevn(mouevn)) {
        evn->inpdev = INPDEV_MOUSE;
        evn->moubtn = BTN_R;
        evn->moupx = meq_getpx(mouevn);
        evn->moupy = meq_getpy(mouevn);
        return;
    }
}

void line_insertmacro(line_t *line)
{
    bool iscombi;
    int macrolen, i;
    byte *str;

    /* Check if a Hangul is being combined */

    iscombi = line_iscombi(line);

    /* Get a pointer to the input field        */
    /* and complete Hangul combination(if any) */
    /* by setting fixcombi to true             */

    str = line_getstr(line, true);

    /* If Hangul WAS being combined, advance the cursor */
    /* to insert a word next to the Hangul              */

    if (iscombi)
        line_setcurp(line, line_getcurp(line) + 2, line_getlastp(line));

    /* Check if space is enough */

    if (line_getcurp(line) + 4 >= line_getmax(line)) return;

    /* Insert blanks */

    macrolen = strlen(MOUSEMACRO);
    for (i = 0; i < macrolen; i++)
        line_streins(line);  /* Insert 1-byte space each */

    /* Copy MOUSEMACRO except for '\0' */

    strncpy(str + line_getcurp(line), MOUSEMACRO, macrolen);

    /* Set the string */

    line_setstr(line, str);

    /* Update(output) only after min(curp, lastp) set by line_setcurp */

    line_putstr(line, false);
}

void evn_proc(line_t *line, evn_t *evn)
{
    int newpos;

    /* If no mouse event, do nothing */

    if (evn_getinpdev(evn) != INPDEV_MOUSE) return;

    /* Process the event according to whether the mouse button */
    /* was pressed INSIDE or OUTSIDE the input field           */

    if (line_isinfield(line, evn_getmoupx(evn), evn_getmoupy(evn))) {

        if (evn_islbtn(evn) || evn_isrbtn(evn)) {

            /* Move the current position */

            newpos = line_calcurp(line, evn_getmoupx(evn));
            line_setcurp(line, newpos, newpos);

            /* Insert a macro */

            if (evn_isrbtn(evn))
                line_insertmacro(line);
        }

    } else {  /* If outside */

        if (evn_islbtn(evn))  /* Generate <Enter> key */
            evn_setxkey(evn, ENTER);
        else if (evn_isrbtn(evn)) {  /* Move the input field */
            line_setpxy0(line, evn->moupx, evn_getmoupy(evn));
            line_putstr(line, true);
        }
    }
}

void main(void)
{
    byte string[MAXLEN + 1];
    line_t *line;
    evn_t evn;
    xkey_t *xkey;

    /* Initialize the library and show the mouse */

    inithanlib(FIXRESMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    if (hgraphresult()<NOERROR)
        puterr("This program does not run in MDA, CGA or EGA!", 1);

    if (meq_init(MOU_ARROW) < NOERROR)
        puterr("This program requires a mouse!", 1);

    mou_show();

    /* Display usage */

    hsetcolor(LIGHTGRAY);
    hgotoxy(1, 12);
    hprintxf("$15c<< ·³b Ï©—a ¦ >>\n");
    hprintxf(" a¶¯a $14c¶E½¢$c ¤áËe:   $15cÄá¬á ·¡•·\n");
    hprintxf(" a¶¯a $14cµ¡Ÿe½¢$c ¤áËe: $15c”e´á( Ça¡) ¬s·³\n");
    hprintxf("\n$15c<< ·³b Ï©—a ¶A¦ >>\n");
    hprintxf(" a¶¯a $14c¶E½¢$c ¤áËe:   $15c<Enter> ‹i®A ¬—¬÷\n");
    hprintxf(" a¶¯a $14cµ¡Ÿe½¢$c ¤áËe: $15c·³b Ï©—a ·¡•·\n");

    /* Initialize long-line input */

    hsetcolor(WHITE);
    hsetbkcolor(BLUE);
    hgotoxy(1, 3);
    strcpy(string, "´a¢ ˆáa ·³bÐa­A¶a.");

    line = line_getlongline(string, MAXLEN, FIELDLEN);
    if (line == NULL) puterr("Out of memory!", 1);

    /* Main loop */

    do {
        /* Get a event */

        evn_get(&evn);

        /* Process the event */

        evn_proc(line, &evn);

        /* Process key input if any, or blink the cursor */

        xkey = evn_getxkey(&evn);
        line_getlongline_c(&line, xkey);

        /* Display status */

        if (xkey_isinput(xkey))
            hprintxfxy(1, 5, "$4b$14c‹i®A Å¡—a:$c %04XH  "
                       "$14c¯aÄ… Å¡—a:$c %04XH, $14c®áÏaËa ¬wÈ:$c %04XH",
                       xkey_get(xkey), xkey_getscan(xkey),
                       xkey_getstatus(xkey));
        if (!line_isend(line) && evn_getinpdev(&evn) > INPDEV_NONE) {
            hprintxfxy(1, 6, "$4b$14cÑe¸ ¶áÃ¡:$c %2d  "
                       "$14c»¢¸å(ˆ—¯¥–I) ¶áÃ¡:$c %2d", line_getcurp(line),
                       line_getlastp(line));
            hprintxfxy(1, 7, "$4b$14cÑe¸ ¤áÌá ¶w:$c \"%-40s\"",
                       line_getstr(line, false));
        }

    } while (!line_isend(line));

    /* Display the result */

    hgotoxy(1, 9);
    hprintf("·³b ‰i‰Á: \"%s\"\n", string);

    /* Wait for a key input */

    hprintf("´a¢ ‹i®Aa ’Ÿa­A¶a...");
    hpause();
}
