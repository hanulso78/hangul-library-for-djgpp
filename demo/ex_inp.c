/* File EX_INP.C: An example of line_... functions */

#include <string.h>
#include <string.h>

#include "ascii.h"
#include "hanin.h"
#include "haninp.h"
#include "hanlib.h"
#include "hanmeq.h"
#include "hanwcord.h"
#include "hanwout.h"

#define MAXLEN 24

#define PADWID 20
#define PADHGT 11
#define PADOFFX ((PADWID * 8 - 30 * 4) / 2)
#define PADOFFY ((PADHGT * 16 - 30 * 4) / 2)

typedef struct {
    int px, py, width, height;
    byte key;
    byte *label;
    int color;
} btn_t;

btn_t numbtn[] = {
    { 0, 90, 58, 28, '0',   "0",     BLUE },
    { 0, 60, 28, 28, '1',   "1",     BLUE },
    {30, 60, 28, 28, '2',   "2",     BLUE },
    {60, 60, 28, 28, '3',   "3",     BLUE },
    { 0, 30, 28, 28, '4',   "4",     BLUE },
    {30, 30, 28, 28, '5',   "5",     BLUE },
    {60, 30, 28, 28, '6',   "6",     BLUE },
    { 0, 00, 28, 28, '7',   "7",     BLUE },
    {30, 00, 28, 28, '8',   "8",     BLUE },
    {60, 00, 28, 28, '9',   "9",     BLUE },
    {90, 60, 28, 28, '.',   ".",     GREEN},
    {90, 30, 28, 28, '-',   "-",     GREEN},
    {90, 00, 28, 28, BS,    "BS",    CYAN },
    {60, 90, 58, 28, ENTER, "Enter", RED  },
    { 0,  0,  0,  0,  0,    "",      0    },
};

window_t input, numpad;

void define_windows(void)
{
    /* Default window */

    hsetbkcolor(HDARKGRAY);

    /* Input window */

    hsetwindow(&input, 20, 6, -40, -7, HWHITE, HBLACK, DEFWIN);

    /* Numericpad window */

    hsetwindow(&numpad, 30, 14, -PADWID, -PADHGT, HWHITE, HLIGHTGRAY, DEFWIN);
}

void config_screen(void)
{
    btn_t *btn;

    hclrscr();

    hsettextjustify(CENTER_TEXT);
    hprintfxy(hgetwidth() / 2, 2, "line_... Ðq® ¯¡Ðñ µ¹A");
    hprintfxy(hgetwidth() / 2, 3, "¸aÌe £¹  a¶¯a ·³b »¡¶¥");
    hprintfxy(hgetwidth() / 2, 4, "(­¡¯aµA _hook...ˆa ¸åÑa ´ô·qµA ·A·)");

    hsetcurwindow(&numpad);
    hclrscr();

    hsettextjustify(CENTER_TEXT);

    for (btn = numbtn; btn->key; btn++) {
        hsolidbarpxy(PADOFFX + btn->px, PADOFFY + btn->py, -btn->width,
                     -btn->height, HCOLOR(btn->color));
        hrectangle(PADOFFX + btn->px, PADOFFY + btn->py, -btn->width,
                   -btn->height, HYELLOW);
        hsetbkcolor(HCOLOR(btn->color));
        hputspxy(PADOFFX + btn->px + btn->width / 2,
                 PADOFFY + btn->py + btn->height / 2 - hgetlinespace() / 2,
                 btn->label);
    }

    hsetcurwindow(&input);
    hclrscr();

    hprintf("\n Enter number: ");
}

int check_btn(int px, int py)
{
    btn_t *btn;

    px -= PADOFFX, py -= PADOFFY;
    for (btn = numbtn; btn->key; btn++) {
        if (px < btn->px || px > btn->px + btn->width - 1) continue;
        if (py < btn->py || py > btn->py + btn->height - 1) continue;
        break;
    }

    return (btn->key);
}

void get_numdata(byte *numdata, byte *picture)
{
    bool isfirst = true;
    int px, py;
    xkey_t xkey;
    mouevnque_t *mouevn;
    line_t *line;

    hsetbkcolor(HDARKGRAY);

    line = line_getdata(numdata, picture);
    if (line == NULL) puterr("Out of memory", 1);

    /* Turn on reverse attribute and update the entire input field */

    hsetreverse(true);
    line_putstr(line, true);

    do {
        /* Get a key without waiting */

        getxkey(&xkey);

        if (xkey_get(&xkey) == 0 && (mouevn = meq_getevn()) != NULL) {
            if (meq_isldownevn(mouevn)) {
            px = apx2wpx(&numpad, meq_getapx(mouevn));
            py = apy2wpy(&numpad, meq_getapy(mouevn));
            xkey_set(&xkey, check_btn(px, py));
            }
        }

        /* If the first key is input,                                   */
        /* turn off reverse attribute and update the entire input field */

        if (xkey_get(&xkey) && isfirst) {
            isfirst = false;
            hsetreverse(false);
            line_putstr(line, true);
        }

        /* Blink the cursor if no input, or process the key input if any */

        line_getdata_c(&line, &xkey);

        /* Do until ENTER or ESC is pressed */

    } while (!line_isend(line));

    hsetbkcolor(HBLACK);
}

void main(void)
{
    int i;
    byte numdata[MAXLEN + 1], picture[MAXLEN + 1];

    /* Initialize the library */

    inithanlib(STDMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program does not run in MDA, CGA or EGA!", 1);

    /* Color mapping */

    for (i = 0; i <= MAXCOLORS; i++)
        hsetcolormap(i, (hgetmaxcolor() == MAXCOLORS) ? i : i / 8);

    /* Define windows */

    define_windows();

    /* Configure the screen */

    config_screen();

    /* Show the mouse */

    meq_init(MOU_ARROW16);
    mou_show();

    /* Set the shape and color of the cursor */

    hsetbufcursor(FRAMECURSOR, FRAMECURSOR, HYELLOW);

    /* Set options of hgetdata, alterable by user */

    _allowfirstdelline = true;
    _allowcanceldelline = true;
    _restoreline = true;
    _endcursor = true;

    _confirm = true;
    _cuttail = true;

    /* Get a number with 'F' format */

    memset(numdata, ' ', MAXLEN);
    numdata[MAXLEN] = '\0';
    strncpy(numdata, "123.45", 6);
    memset(picture, 'F', MAXLEN);
    picture[MAXLEN] = '\0';
    get_numdata(numdata, picture);

    /* Output the result */

    hprintxf("\n\n Number: $8b%s\n\n", numdata);

    /* Wait for a key */

    hprintf(" ´a¢ ‹i®Aa ’Ÿa­A¶a...");
    hpause();
}
