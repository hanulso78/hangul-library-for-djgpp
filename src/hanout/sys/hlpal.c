/*
 *      File HLPAL.C
 *      Palette functions
 *
 *      DJGPP port of HSETPAL.C, HGETPAL.C, HRSETPAL.C, HSETRGB.C,
 *      HGETRGB.C, HSETARGB.C and HGETARGB.C.  The EGA palette registers
 *      are set through the video BIOS, the color registers of the VGA DAC
 *      through its I/O ports.
 */


#include <dpmi.h>
#include "hancolor.h"
#include "handetec.h"
#include "hanout.h"
#include "_hanout.h"

#define DAC_READINDEX  0x3c7
#define DAC_WRITEINDEX 0x3c8
#define DAC_DATA       0x3c9


/** EGA palette registers **************************************************/

void hsetpalette(int colornum, int color)
{
    if (_hmaxcolor != MAXLOCOLOR) return;
    if (colornum < 0 || colornum > MAXLOCOLOR) return;
    if (color < 0 || color > 0x3f) return;

    hl_int10(0x1000, (color << 8) | colornum, 0, 0);
}

int hgetpalette(int colornum)
{
    __dpmi_regs r;

    if (_hmaxcolor != MAXLOCOLOR) return ERROR;
    if (_isega) return ERROR;
    if (colornum < 0 || colornum > MAXLOCOLOR) return ERROR;

    memset(&r, 0, sizeof(r));
    r.x.ax = 0x1007;
    r.x.bx = colornum;
    __dpmi_int(0x10, &r);
    return r.h.bh;
}

static byte defaultpalette[MAXLOCOLOR + 1 + 1] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x14, 0x07,
    0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
    0x00
};

void hresetpalette(void)
{
    int i;

    if (_hmaxcolor != MAXLOCOLOR) return;

    for (i = 0; i <= MAXLOCOLOR; i++)
        hl_int10(0x1000, (defaultpalette[i] << 8) | i, 0, 0);
    hl_int10(0x1001, defaultpalette[MAXLOCOLOR + 1] << 8, 0, 0);
}


/** Color registers of the VGA DAC *****************************************/

void hsetrgbpalette(int colornum, const rgbpalette_t palette)
{
    if (_isega) return;
    if (_hmaxcolor != MAXLOCOLOR && _hmaxcolor != MAXMIDCOLOR) return;
    if (colornum < 0) return;
    if (_hmaxcolor == MAXLOCOLOR && colornum > 0x3f) return;
    if (_hmaxcolor == MAXMIDCOLOR && colornum > MAXMIDCOLOR) return;

    outportb(DAC_WRITEINDEX, colornum);
    outportb(DAC_DATA, palette[RGB_RED] >> 2);
    outportb(DAC_DATA, palette[RGB_GREEN] >> 2);
    outportb(DAC_DATA, palette[RGB_BLUE] >> 2);
}

void hgetrgbpalette(int colornum, rgbpalette_t palette)
{
    if (_isega) return;
    if (_hmaxcolor != MAXLOCOLOR && _hmaxcolor != MAXMIDCOLOR) return;
    if (colornum < 0) return;
    if (_hmaxcolor == MAXLOCOLOR && colornum > 0x3f) return;
    if (_hmaxcolor == MAXMIDCOLOR && colornum > MAXMIDCOLOR) return;

    outportb(DAC_READINDEX, colornum);
    palette[RGB_RED]   = inportb(DAC_DATA) << 2;
    palette[RGB_GREEN] = inportb(DAC_DATA) << 2;
    palette[RGB_BLUE]  = inportb(DAC_DATA) << 2;
}

/* Set color registers; the values are shifted right by shift bits to get */
/* the 6 bits of the DAC.  Shared with hresetallrgbpalette.               */

void _hsetdacblock(int first, int number, const rgbpalette_t palettes[],
                   int shift)
{
    int i;

    if (first < 0 || number <= 0) return;
    outportb(DAC_WRITEINDEX, first);
    for (i = 0; i < number && first + i < 256; i++) {
        outportb(DAC_DATA, palettes[i][RGB_RED] >> shift);
        outportb(DAC_DATA, palettes[i][RGB_GREEN] >> shift);
        outportb(DAC_DATA, palettes[i][RGB_BLUE] >> shift);
    }
}

void hsetallrgbpalette(int first, int number, const rgbpalette_t palettes[])
{
    if (_hmaxcolor != MAXMIDCOLOR) return;

    _hsetdacblock(first, number, palettes, 2);
}

void hgetallrgbpalette(int first, int number, rgbpalette_t palettes[])
{
    int i;

    if (_hmaxcolor != MAXMIDCOLOR) return;
    if (first < 0 || number <= 0) return;

    outportb(DAC_READINDEX, first);
    for (i = 0; i < number && first + i < 256; i++) {
        palettes[i][RGB_RED]   = inportb(DAC_DATA) << 2;
        palettes[i][RGB_GREEN] = inportb(DAC_DATA) << 2;
        palettes[i][RGB_BLUE]  = inportb(DAC_DATA) << 2;
    }
}
