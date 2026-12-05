/* File EX_MKEY.C: An example of MEQ with keyboard emulation */

#include "ascii.h"
#include "extkey.h"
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

    for (y = 64; y <= hgetmaxpy() - 16; y++)
        hhline(0, y, hgetpwidth(), HCOLOR(y % 16));

    /* Print usage */

    hprintfxy(1, 1, " ¶E½¢ ¤áËe·i ’‰œö”a ™V”a Ð ¥¡¯³¯¡µ¡."
              "           <ESC> ¹·ža, <Space> ÑÁ¡e Á¡‹¡ÑÁ");
    hprintfxy(1, 2, "<Arrow>: 16¸ñ³¢ ·¡•·, <Ctrl-Arrow>: 1¸ñ³¢ ·¡•·");
    hprintfxy(1, 3, "<LeftShift>: ¶E½¢ ¤áËe, <RightShift>: µ¡Ÿe½¢ ¤áËe");
    hprintfxy(1, 4, "<LeftShift-Arrow>: ¶E½¢ ¤áËe i‹¡");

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

void process_key(xkey_t *xkey)
{
    int c, i, delx, dely;
    word status;
    moubtnstat_t btnstat;
    static struct {
        int key, delx, dely;
    } keytbl[] = {
        {LEFTARROW, -16, 0}, {RIGHTARROW, +16, 0},
        {UPARROW, 0, -16}, {DOWNARROW, 0, +16},
        {CTRL_LEFT, -1, 0}, {CTRL_RIGHT, +1, 0},
        {CTRL_UP, 0, -1}, {CTRL_DOWN, 0, +1},
    };

    /* Check button status */

    status = xkey_getstatus(xkey);
    btnstat = BTN_NONE;
    if (status & LEFT_SHIFT) btnstat |= BTN_L;
    if (status & RIGHT_SHIFT) btnstat |= BTN_R;

    /* Check move event */

    c = xkey_get(xkey), delx = dely = 0;
    for (i = 0; i < sizeof(keytbl) / sizeof(*keytbl); i++)
        if (c == keytbl[i].key) {
            delx = keytbl[i].delx, dely = keytbl[i].dely;
            break;
        }

    /* Generate a event */

    mou_genevn(btnstat, delx, dely);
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
    xkey_t xkey;

    /* Initialize the library, Fix-Res Mode, Autodetecting */

    inithanlib(FIXRESMODE, HANDETECT, HAN8GD1, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program does not run in MDA, CGA or EGA!", 1);

    /* Color mapping */

    for (i = 0; i <= MAXCOLORS; i++)
        hsetcolormap(i, (hgetmaxcolor() == MAXCOLORS) ? i : i % 2);

    /* Set options for the mouse library */

    _mouforceinit = true;     /* To emulate the mouse with the keyboard   */
    _moudisablebios = false;  /* If true, the real mouse will be disabled */
    _mouswapbtn = false;      /* If true, buttons will be swapped         */

    /* Initialize the Mouse Event Queue */

    meq_init(MOU_ARROW);

    /* Set the mouse window */

    mou_setwindow(1, 5, hgetmaxx(), hgetmaxy() - 1);

    /* Configure the screen */

    config_screen();

    /* Shot the mouse cursor */

    mou_show();

    /* Main loop */

    for (; ; ) {
        getxkey(&xkey);

        process_key(&xkey);

        c = xkey_get(&xkey);
        if (c == ESC) break;
        else if (c == ' ') config_screen();

        while (!meq_isempty()) process_event();

        print_status();
    }
}
