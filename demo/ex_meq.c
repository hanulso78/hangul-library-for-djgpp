/* File EX_MEQ.C: An example of the Mouse Event Queue */

#include "ascii.h"
#include "hanclip.h"
#include "hanlib.h"
#include "hanmeq.h"
#include "hanmou.h"

void config_screen(void)
{
    int y;

    mou_hide();

    /* Clear the entire screen */

    hsetbkcolor(HGREEN);
    hclrscr();

    /* Configure the background */

    for (y = 16; y <= hgetmaxpy() - 16; y++)
        hhline(0, y, hgetpwidth(), HCOLOR(y % 16));

    /* Print usage */

    hprintfxy(1, 1, " ¶E½¢ ¤áËe·i ’‰œö”a ™V”a Ð ¥¡¯³¯¡µ¡."
              "           <ESC> ¹·ža, <Space> ÑÁ¡e Á¡‹¡ÑÁ");

    /* Activate clipping and virtual coordinates */

    hsetclip(true);
    hsetvcoord(true);

    /* Show the mouse */

    mou_show();
}

void print_bitmapxy(word data)
{
    int i;

    for (i = 0; i < 16; i++)
        if ((data << i) & 0x8000) hputs("*");
        else hputs("-");
}

void print_status(void)
{
    hgotoxy(1, hgetmaxy());

    /* Current event */

    hprintf(" ·¡¥EËa ");
    print_bitmapxy(meq_getcurevn());

    /* Button status */

    hprintf("        ¤áËe ¬wÈ [L=%d,R=%d,C=%d]",
            mou_isldown(), mou_isrdown(), mou_iscdown());

    /* Coordinates of hot spot */

    hprintf("        »¡¸â¸ñ [%3d,%3d]", mou_getpx(), mou_getpy());
}

void process_event(void)
{
    int mouapx, mouapy;
    mouevnque_t *mouevn;

    /* Get a event from the queue */

    mouevn = meq_getevn();

    /* Get coordinates of the hot spot from the event */

    mouapx = meq_getapx(mouevn);
    mouapy = meq_getapy(mouevn);

    /* Check the double click and the left-button-pressed events */

    if (meq_isldblclickevn(mouevn))
        hsolidbarpxy(mouapx - 5, mouapy - 5, mouapx + 5, mouapy + 5, HCYAN);
    else if (meq_isldownevn(mouevn)) {
        hsolidbarpxy(mouapx - 3, mouapy - 3, mouapx + 3, mouapy + 3, HYELLOW);
        hsolidbarpxy(mouapx - 1, mouapy - 1, mouapx + 1, mouapy + 1, HLIGHTRED);
    }

    /* Check the left-button-released event */

    if (meq_islupevn(mouevn)) {
        hsolidbarpxy(mouapx - 3, mouapy - 3, mouapx + 3, mouapy + 3, HBLACK);
        hsolidbarpxy(mouapx - 1, mouapy - 1, mouapx + 1, mouapy + 1, HRED);
    }

    /* Check the left-button-dragged event */

    if (meq_isldragevn(mouevn))
        hsolidbarpxy(mouapx - 1, mouapy - 1, mouapx + 1, mouapy + 1, HWHITE);
}

void main(void)
{
    int i, c;

    /* Initialize the library, Fix-Res Mode, Autodetecting */

    inithanlib(FIXRESMODE, HANDETECT, HAN8GD1, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program does not run in MDA, CGA or EGA!", 1);

    /* Color mapping */

    for (i = 0; i <= MAXCOLORS; i++)
        hsetcolormap(i, (hgetmaxcolor() == MAXCOLORS) ? i : i % 2);

    /* Initialize the Mouse Event Queue with MOU_ARROW */

    meq_init(MOU_ARROW);

    /* Set the mouse window */

    mou_setwindow(1, 2, hgetmaxx(), hgetmaxy() - 1);

    /* Configure the screen */

    config_screen();

    /* Shot the mouse cursor */

    mou_show();

    /* Main loop */

    while ((c = getkey()) != ESC) {
        if (c == ' ') config_screen();

        print_status();

        while (!meq_isempty()) process_event();
    }
}
