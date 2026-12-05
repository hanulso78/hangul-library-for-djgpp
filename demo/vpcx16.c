/*
 *      File VPCX16.C
 *      16 Color PCX Library
 *      '94.1.25-30
 *      '96.3.17-18
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <stdio.h>
#include <dos.h>
#include <string.h>

#include "handetec.h"
#include "hanout.h"

#include "vpcx.h"


static int pcx16__readband(const pcxinfo_t *pcxinfo, int bandwidth);
static int pcx16__readscanline(const pcxinfo_t *pcxinfo);
static void pcx16__separatepixel(const pcxinfo_t *pcxinfo);
static void pcx16__copyline(const pcxinfo_t *pcxinfo, int py, int bandwidth);
static void pcx16__setrgbpalette(const rgbpalette_t rgbpalette[]);
static void pcx16__setpalette(const rgbpalette_t rgbpalette[]);
static int pcx16__rgb2color(const rgbpalette_t rgb);


int pcx16_openfile(pcxinfo_t *pcxinfo, char *filename)
{
    int result;
    long buffsize;

    /* Open the PCX file */

    result = pcx__openfile(pcxinfo, filename);
    if (result < NOERROR) {
        if (pcxinfo->fp != NULL) fclose(pcxinfo->fp);
        return result;
    }

    /* Check ncolors */

    if (pcxinfo->ncolors != 16) return ERR_PCX_INVALIDCOLOR;

    /* Allocate pcxinfo->buf */

    pcxinfo->buf = (pcxbuf_t *)calloc(1, sizeof(pcxbuf_t));
    if (pcxinfo->buf == NULL) return ERR_PCX_OUTOFMEM;

    /* Allocate a band buffer */

    buffsize = 4 * sizeof(int) +
               (long)pcxinfo->bytewidth * _pcxbandwidth * pcxinfo->bpp;
    pcxinfo->buf->band = (byte far *)farmalloc(buffsize);
    if (pcxinfo->buf->band == NULL) return ERR_PCX_OUTOFMEM;

    /* Allocate a line buffer */

    buffsize = pcxinfo->bpl * pcxinfo->bpp;  /* >= pcxinfo->totalbytes */
    pcxinfo->buf->line = (byte far *)farmalloc(buffsize);
    if (pcxinfo->buf->line == NULL) return ERR_PCX_OUTOFMEM;

    /* Allocate a extra buffer if packed pixel */

    if (pcxinfo->ispacked) {
        pcxinfo->buf->extra = (byte far *)farmalloc(buffsize);
        if (pcxinfo->buf->extra == NULL) return ERR_PCX_OUTOFMEM;
    } else pcxinfo->buf->extra = NULL;

    return NOERROR;
}

int pcx16_readfile(const pcxinfo_t *pcxinfo, int px, int py)
{
    int rest, offset;
    int bandwidth;
    int result;

    rest = pcxinfo->ysize, offset = 0;
    for (; rest > 0; rest -= bandwidth, offset += bandwidth) {

        /* Calculate the width of the band */

        if (rest > _pcxbandwidth) bandwidth = _pcxbandwidth;
        else bandwidth = rest;

        /* Read all the scan lines in the band */

        result = pcx16__readband(pcxinfo, bandwidth);
        if (result < NOERROR) return result;

        /* Display the image in the band */

        hputimage(px, py + offset, pcxinfo->buf->band);
    }

    return NOERROR;
}

static int pcx16__readband(const pcxinfo_t *pcxinfo, int bandwidth)
{
    int py;
    int result;
    int far *imageheader;

    /* Set the header of the image used by the hputimage function */

    imageheader = (int far *)pcxinfo->buf->band;

    imageheader[0] = pcxinfo->xsize;      /* Width of the image      */
    imageheader[1] = bandwidth;           /* Height of the image     */
    imageheader[2] = 0;                   /* Unshifted image         */
    imageheader[3] = pcxinfo->bytewidth;  /* Byte width of the image */

    /* Read all the scan lines in the band */

    for (py = 0; py < bandwidth; py++) {

        /* Read a scan line with error checking from the PCX file */

        result = pcx16__readscanline(pcxinfo);
        if (result < NOERROR) return result;

        /* If packed pixel, separate the bits of a pixel into each plane */

        if (pcxinfo->ispacked) pcx16__separatepixel(pcxinfo);

        /* Copy each plane of the line buffer to the band buffer */

        pcx16__copyline(pcxinfo, py, bandwidth);
    }

    return NOERROR;
}

static int pcx16__readscanline(const pcxinfo_t *pcxinfo)
{
    int n, c, run;

    /* Read and decode a scan line into the line buffer */

    for (n = 0; n < pcxinfo->totalbytes; ) {
        c = fgetc(pcxinfo->fp);
        if (c == EOF) return ERR_PCX_UNEXPECTEDEOF;  /* Reading error */

        if ((c & 0xc0) == 0xc0) {
            run = c & 0x3f;
            c = fgetc(pcxinfo->fp);
            if (c == EOF) return ERR_PCX_UNEXPECTEDEOF;
            if (n + run > pcxinfo->totalbytes)
                 return ERR_PCX_DECODINGERROR;  /* Decoding error */
            else while (run--) pcxinfo->buf->line[n++] = c;
        } else pcxinfo->buf->line[n++] = c;
    }

    return NOERROR;
}

static void pcx16__separatepixel(const pcxinfo_t *pcxinfo)
{
    bool high;  /* If true, high nibble, otherwise low nibble */
    byte bitmask;
    byte far *tempbuf;
    int pixel;
    int px, i, plane;

    /* Swap pointers to the buffers */

    tempbuf = pcxinfo->buf->line;
    pcxinfo->buf->line = pcxinfo->buf->extra;
    pcxinfo->buf->extra = tempbuf;

    /* Separate bits from a pixel in the extra buffer */
    /* into each plane in the line buffer             */

    px = i = 0, high = true;
    for (; px < pcxinfo->xsize; px++, i += !(high != high)) {

        /* Fetch a 4-bit pixel from the extra buffer */

        pixel = pcxinfo->buf->extra[i] >> (high * 4);

        /* Separate bits from a pixel into each plane */

        plane = 0;
        bitmask = 0x80 >> (px & 0x07);
        tempbuf = &pcxinfo->buf->line[px / 8];
        for (; plane < pcxinfo->bpp; plane++, tempbuf += pcxinfo->bpl)
            if (pixel & (0x01 << plane)) *tempbuf |= bitmask;
            else *tempbuf &= ~bitmask;
    }
}

static void pcx16__copyline(const pcxinfo_t *pcxinfo, int py, int bandwidth)
{
    int plane, offset;

    /* Copy each plane of the line buffer to the band buffer */

    for (plane = 3, offset = 0; plane >= 0; offset += pcxinfo->bpl, plane--)
        farmemcpy(pcxinfo->buf->band + 4 * sizeof(int) +
                  (plane * bandwidth + py) * pcxinfo->bytewidth,
                  pcxinfo->buf->line + offset, pcxinfo->bytewidth);
}

void pcx16_setcolormap(const pcxinfo_t *pcxinfo)
{
    /* Set the palette if the palette information exists */

    if (pcxinfo->ispalette)
        if (_isega) pcx16__setpalette(pcxinfo->palette);
        else pcx16__setrgbpalette(pcxinfo->palette);
}

static void pcx16__setrgbpalette(const rgbpalette_t rgbpalette[])
{
    int colornum;

    /* Set the VGA palette to a RGB palette */

    hresetpalette();
    for (colornum = 0; colornum <= MAXCOLORS; colornum++)
        hsetrgbpalette(hgetpalette(colornum), rgbpalette[colornum]);
}

static void pcx16__setpalette(const rgbpalette_t rgbpalette[])
{
    int colornum;

    /* Set the EGA palette to a RGB palette */

    for (colornum = 0; colornum < 16; colornum++)
        hsetpalette(colornum, pcx16__rgb2color(rgbpalette[colornum]));
}

static int pcx16__rgb2color(const rgbpalette_t rgb)
{
    int color;

    /* Convert a RGB palette to an EGA color number */

    color = 0;
    color |= ((rgb[0] >> 1) & 0x20) | ((rgb[0] >> 5) & 0x04);
    color |= ((rgb[1] >> 2) & 0x10) | ((rgb[1] >> 6) & 0x02);
    color |= ((rgb[2] >> 3) & 0x08) | ((rgb[2] >> 7) & 0x01);

    return color;
}
