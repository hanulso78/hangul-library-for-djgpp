/* File EX_CLE1K.C: An example of clipping for the 1024x768x16 mode */

#include <stdlib.h>
#include <dos.h>
#include <stdlib.h>
#include <time.h>

#include "ascii.h"
#include "hanclip.h"
#include "hanlib.h"

bool _isactive;
byte far *_linebuf[4];
byte far *_lightbuf, far *_darkbuf;

void demo_backscroll(void)  /* For _hbackscroll */
{
    int i, px0;

    hwindow(41, 31, -20, -10);

    for (i = 0; i <= hgetmaxpy(); i += 2) {
        hhline(0, i + 0, hgetpwidth(), WCOLOR(8 + i / 2 % 8));
        hhline(0, i + 1, hgetpwidth(), WCOLOR(8 + i / 2 % 8));
    }

    hsetbkcolor(WBLACK);
    px0 = hgetpwidth() / 2;

    for (i = 4; i > 0; i--)
        hbackscrollpxy(px0 - i * 18, 0, -(i * 36), -hgetpheight(), i * 2);
}

void demo_clrscr(void)  /* For _hclrscr */
{
    int i, px0, py0;

    hwindow(61, 11, -20, -10);

    px0 = hgetpwidth() / 2, py0 = hgetpheight() / 2;
    for (i = 8; i > 0; i--)
        hsolidbarpxy(px0 - i * 9, py0 - i * 9, -(i * 18), -(i * 18),
                     WCOLOR(7 + i));
}

void demo_getimage(void)  /* For _hgetimage */
{
    int px, py;

    hwindowpxy(0, 0, hgetmaxapx(), hgetmaxapy());

    _lightbuf = (byte far *)farmalloc(himagesize(0, 0, -20, -20));
    _darkbuf = (byte far *)farmalloc(himagesize(0, 0, -20, -20));
    if (_darkbuf == NULL) puterr("Out of memory", 1);

    for (py = 0; py < 20; py++)
        for (px = 0; px < 20; px++)
            hputpixel(1 + px, 1 + py, WCOLOR(8 + (px + py) % 8));
    hgetimage(1, 1, -20, -20, _lightbuf);

    for (py = 0; py < 20; py++)
        for (px = 0; px < 20; px++)
            hputpixel(1 + px, 1 + py, WCOLOR((px + py) % 8));
    hgetimage(1, 1, -20, -20, _darkbuf);

    hclrscrpxy(1, 1, -20, -20);
}

void demo_hvline(void)  /* For _hhline and _hvline */
{
    int px, py;

    hwindow(81, 31, -20, -10);

    for (py = 0; py <= hgetmaxpy(); py++)
        hhline(0, py, py, WCOLOR(8 + py % 8));
    for (px = 0; px <= hgetmaxpx(); px++)
        hvline(px, 0, px, WCOLOR(8 + px % 8));
}

void demo_putfont(void)  /* For _hputfont8x16, _hputfont16x16 */
{
    int i;

    hwindow(21, 11, -20, -10);

    hsetoutputmode(OVERWRITE);
    for (i = 0; i < 8; i++)
        hprintxfpxy(16 + i, y2py(2 + i), "$%dc$%dbTurboC ÐeœaÏa¡",
                    WCOLOR(8 + i), WCOLOR(15 - i));
}

void demo_putfontnm(void)  /* For _hputfont8nx16m, _hputfont16nx16m */
{
    int i;

    hwindow(41, 21, -20, -10);

    hsetoutputmode(OVERWRITE_ENLARGE);
    hsetenlarge(1, 2);
    for (i = 0; i < 4; i++)
        hprintxfpxy(16 + i, 16 + y2py(1 + i), "$%dc$%dbTurboC ÐeœaÏa¡",
                    WCOLOR(15 - i), WCOLOR(8 + i));
}

void demo_putimage(void)  /* For _hputimage */
{
    int px, py;

    hwindow(21, 31, -20, -10);

    for (py = 7; py < hgetpheight() - 20; py += 21)
        for (px = 3; px < hgetpwidth() - 20; px += 21)
            hputimage(px + (py - 7) % 8, py,
                      _isactive ? _lightbuf : _darkbuf);
}

void demo_putORfont(void)  /* For _hputORfont8x16, _hputORfont16x16 */
{
    int i;

    hwindow(81, 11, -20, -10);

    for (i = 0; i <= hgetmaxpy(); i++)
        hhline(0, i, hgetpwidth(), i % 8);

    hsetoutputmode(OVERLAP);
    for (i = 0; i < 8; i++)
        hprintxfpxy(16 + i, y2py(2 + i), "$%dcTurboC ÐeœaÏa¡",
                    WCOLOR(8 + i));
}

void demo_putORfontnm(void)  /* For _hputORfont8nx16m, _hputORfont16nx16m */
{
    int i;

    hwindow(61, 21, -20, -10);

    for (i = 0; i <= hgetmaxpy(); i++)
        hhline(0, i, hgetpwidth(), i % 8);

    hsetoutputmode(OVERLAP_ENLARGE);
    hsetenlarge(1, 2);
    for (i = 0; i < 4; i++)
        hprintxfpxy(16 + i, 16 + y2py(1 + i), "$%dcTurboC ÐeœaÏa¡",
                    WCOLOR(15 - i));
}

void demo_putpixel(void)  /* For _hputpixel */
{
    int px, py;

    hwindow(21, 21, -20, -10);

    for (py = 0; py <= hgetmaxpy(); py++)
        for (px = 0; px <= hgetmaxpx(); px++) {
            if ((px + py) % 2 == 0) continue;
            hputpixel(px, py, WCOLOR(8 + (px + py) / 2 % 8));
        }
}

void demo_putsprite(void)  /* For _hputsprite */
{
    static byte shape[(15 * 15 + 1) / 2] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf0, 0x0f,
        0xf0, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0xf0,
        0xf0, 0x00, 0x00, 0x00, 0xf0, 0xf0, 0x0f, 0x00,
        0xf0, 0x00, 0x00, 0xf0, 0x0f, 0x00, 0xf0, 0x00,
        0xf0, 0x00, 0xf0, 0x00, 0xf0, 0x0f, 0x00, 0x00,
        0xf0, 0xf0, 0x00, 0x0f, 0x00, 0xf0, 0x00, 0x00,
        0xf0, 0x00, 0x00, 0xf0, 0x0f, 0x00, 0x00, 0xf0,
        0xf0, 0x00, 0x0f, 0x00, 0xf0, 0x00, 0xf0, 0x00,
        0xf0, 0x00, 0xf0, 0x0f, 0x00, 0xf0, 0x00, 0x00,
        0xf0, 0x0f, 0x00, 0xf0, 0xf0, 0x00, 0x00, 0x00,
        0xf0, 0xf0, 0x0f, 0xf0, 0x00, 0x00, 0x00, 0x00,
        0xff, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00,
    };
    static byte bitmask[(15 * 15 + 7) / 8] = {
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc1, 0xff,
        0xc7, 0xfd, 0xdd, 0xf9, 0xf3, 0xf1, 0xc7, 0xe7,
        0xcf, 0xdd, 0xdf, 0xf1, 0xff, 0xc1, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0x80,
    };
    int i, px, py;

    hwindow(81, 21, -20, -10);

    if (_isactive)
        for (i = 0; i < sizeof(shape); i++)
             shape[i] |= (shape[i] << 1) & 0x88;
    else for (i = 0; i < sizeof(shape); i++) shape[i] &= ~0x88;

    for (py = 4; py < hgetpheight() - 17; py += 17)
        for (px = 4; px < hgetpwidth() - 17; px += 17)
            hputsprite(px, py, -15, -15, shape, bitmask);
}

void demo_scroll(void)  /* For _hscroll and _hbackscroll */
{
    int i, px0;

    hwindow(41, 11, -20, -10);
    hsetbkcolor(WBLACK);

    for (i = 0; i <= hgetmaxpy(); i += 2) {
        hhline(0, i + 0, hgetpwidth(), WCOLOR(8 + i / 2 % 8));
        hhline(0, i + 1, hgetpwidth(), WCOLOR(8 + i / 2 % 8));
    }

    px0 = hgetpwidth() / 2;
    for (i = 4; i > 0; i--)
        hscrollpxy(px0 - i * 18, 0, -(i * 36), -hgetpheight(), i * 2);
}

void demo_status(void)
{
    int px0;
    wincoord_t *CCW = hgetCCW();

    hwindow(61, 31, -20, -10);
    px0 = hgetpwidth() / 2;

    hsettextjustify(CENTER_TEXT);

    hsetoutputmode(OVERWRITE_ENLARGE);
    hsetenlarge(1, 2);
    hsetcolor(WLIGHTGREEN);
    hprintfpxy(px0, 16, "ÇiŸ¡Ï· •A¡¡");

    hsetoutputmode(OVERWRITE);
    hsetcolor(WWHITE);
    hprintfpxy(px0, y2py(5), "(%3d,%3d)-(%3d,%3d)", CCW->left, CCW->top,
               CCW->right, CCW->bottom);
    hprintfpxy(px0, y2py(7), "0~4 ¸a•· ¯¡ˆe ˆe‰b");
    hprintfpxy(px0, y2py(8), "Space ®•· ¹¡¸b");
    hprintfpxy(px0, y2py(9), "ESC ¹·ža");

    hsettextjustify(LEFT_TEXT);
}

void demo_drawframe(void)
{
    wincoord_t *CCW = hgetCCW();
    int px = CCW->left - 1, py = CCW->top - 1;
    int width = CCW->width + 2, height = CCW->height + 2;
    long size;

    if (_linebuf[0] == NULL) {
        size = himagesize(-1, -1, -hgetapwidth(), -1);
        _linebuf[0] = (byte far *)farmalloc(size);
        size = himagesize(-1, -1, -1, -hgetapheight());
        _linebuf[1] = (byte far *)farmalloc(size);
        size = himagesize(-1, -1, -hgetapwidth(), -1);
        _linebuf[2] = (byte far *)farmalloc(size);
        size = himagesize(-1, -1, -1, -hgetapheight());
        _linebuf[3] = (byte far *)farmalloc(size);
    }
    if (_linebuf[3] == NULL) puterr("Out of memory!", 1);

    hwindowpxy(0, 0, hgetmaxapx(), hgetmaxapy());

    hgetimage(px, py, -width, -1, _linebuf[0]);
    hgetimage(px + width - 1, py, -1, -height, _linebuf[1]);
    hgetimage(px, py + height - 1, -width, -1, _linebuf[2]);
    hgetimage(px, py, -1, -height, _linebuf[3]);

    hhline(px, py, width, WYELLOW);
    hvline(px + width - 1, py, height, WYELLOW);
    hhline(px, py + height - 1, width, WYELLOW);
    hvline(px, py, height, WYELLOW);
}

void demo_eraseframe(void)
{
    wincoord_t *CCW = hgetCCW();
    int px = CCW->left - 1, py = CCW->top - 1;
    int width = CCW->width + 2, height = CCW->height + 2;

    if (_linebuf[0] == NULL) return;

    hwindowpxy(0, 0, hgetmaxapx(), hgetmaxapy());

    hputimage(px, py, _linebuf[0]);
    hputimage(px + width - 1, py, _linebuf[1]);
    hputimage(px, py + height - 1, _linebuf[2]);
    hputimage(px, py, _linebuf[3]);
}

void demo_setactive(bool isactive)
{
    int i;

    /* Set the color map for MS Windows compatible colors */
    /* to bright colors or dark colors by isactive        */

    _isactive = isactive;
    for (i = 8; i <= MAXCOLORS; i++)
        WCOLOR(i) = isactive ? i : i - 8;
}

void demo_all(void)
{
    demo_backscroll();
    demo_clrscr();
    demo_hvline();
    demo_putfont();
    demo_putfontnm();
    demo_putimage();
    demo_putORfont();
    demo_putORfontnm();
    demo_putpixel();
    demo_putsprite();
    demo_scroll();
    demo_status();
}

bool demo_checkacross(int px, int py, int width, int height)
{
    int px2 = px + width - 1, py2 = py + height - 1;

    if (px2 >= x2px(41) && px < x2px(61) && py2 >= y2py(11) && py2 < y2py(21))
        return true;

    if (px2 >= x2px(41) && px < x2px(61) && py >= y2py(31) && py < y2py(41))
        return true;

    if (px >= x2px(101) || px2 < x2px(21) || py >= y2py(41) || py2 < y2py(11))
        return true;

    if (px >= 1000 || px2 >= 1000) return true;

    return false;
}

void demo_loop(void)
{
    int px, py, width, height;
    int c, interval = 1;

    randomize();

    do {
        /* Get coordinates of a clipping window */

        for (; ; ) {
            px = 1 + random(hgetapwidth() - 2);
            py = 1 + random(hgetapheight() - 2);
            width = 1 + random(hgetapwidth() - 3);
            height = 1 + random(hgetapheight() - 3);

            /* Check screen boundaries */

            if (px + width - 1 > hgetmaxapx() - 1 ||
                py + height - 1 > hgetmaxapy() - 1) continue;

            /* Check if this window acrosses horizontally */
            /* the areas for scrolling and backscrolling  */

            if (!demo_checkacross(px, py, width, height)) break;
        }

        /* Set the current clipping window */

        hsetclipwinpxy(px, py, -width, -height);

        /* Draw frames of the window and print status */

        hsetclip(false);
        demo_setactive(false);
        demo_status();
        demo_setactive(true);
        demo_drawframe();

        /* Output all within the current clipping window with bright colors */

        hsetclip(true);
        demo_setactive(true);
        demo_all();

        /* Check the ESC key */

        switch (c = getkey()) {
        case ESC:
            return;
        case ' ':
            while (!keypressed()) ;
            break;
        default:
            if (c >= '0' && c <= '4') interval = c - '0';
            sleep(interval);
            break;
        }

        /* Output all within the current clipping window with dark colors */

        hsetclip(true);
        demo_setactive(false);
        demo_all();

        /* Erase the frames */

        hsetclip(false);
        demo_eraseframe();

    } while (true);
}

void main(void)
{
    /* Initialize the library */

    inithanlib(HIRESSTDMODE, HANSVGA1024LO, DEFHANFONT, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program supports ONLY SuperVGA!", 1);

    /* Set MS Windows compatible colors */

    hsetwindowspalette(0);

    /* Prepare for demo_putimage */

    demo_getimage();

    /* Configure the screen */

    hsetclipwin(21, 11, -80, -24);
    demo_setactive(false);
    demo_all();

    /* Demo loop */

    demo_loop();
}
