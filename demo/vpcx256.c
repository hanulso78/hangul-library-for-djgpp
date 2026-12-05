/*
 *      File VPCX256.C
 *      256 Color PCX Library
 *      '94.1.30
 *      '96.3.17-18
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <stdio.h>
#include <dos.h>
#include <string.h>

#include "hanout.h"

#include "vpcx.h"


static int pcx256__readband(const pcxinfo_t *pcxinfo, int bandwidth);
static int pcx256__readscanline(const pcxinfo_t *pcxinfo, byte far *linebuf);


int pcx256_openfile(pcxinfo_t *pcxinfo, char *filename)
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

    if (pcxinfo->ncolors != 256) return ERR_PCX_INVALIDCOLOR;

    /* Read the palette information */

    fseek(pcxinfo->fp, -(int)sizeof(pcxinfo->palette), SEEK_END);
    if (fread(pcxinfo->palette, sizeof(pcxinfo->palette), 1, pcxinfo->fp) != 1)
        return ERR_PCX_INVALIDFORMAT;
    fseek(pcxinfo->fp, sizeof(pcxheader_t), SEEK_SET);

    /* Allocate pcxinfo->buf */

    pcxinfo->buf = (pcxbuf_t *)calloc(1, sizeof(pcxbuf_t));
    if (pcxinfo->buf == NULL) return ERR_PCX_OUTOFMEM;

    /* Allocate a band buffer */

    buffsize = 2 * sizeof(int) + (long)pcxinfo->bytewidth * _pcxbandwidth + 1;
    /* +1 for the final extra byte(if any)         */
    /* which is to make header.bytes_per_line even */
    pcxinfo->buf->band = (byte far *)farmalloc(buffsize);
    if (pcxinfo->buf->band == NULL) return ERR_PCX_OUTOFMEM;

    return NOERROR;
}

int pcx256_readfile(const pcxinfo_t *pcxinfo, int px, int py)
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

        result = pcx256__readband(pcxinfo, bandwidth);
        if (result < NOERROR) return result;

        /* Display the image in the band */

        hputimage(px, py + offset, pcxinfo->buf->band);
    }

    return NOERROR;
}

static int pcx256__readband(const pcxinfo_t *pcxinfo, int bandwidth)
{
    int py;
    int result;
    int far *imageheader;
    byte far *linebuf;

    /* Set the header of the image used by the hputimage function */

    imageheader = (int far *)pcxinfo->buf->band;

    imageheader[0] = pcxinfo->xsize;  /* Width of the image  */
    imageheader[1] = bandwidth;       /* Height of the image */

    /* Read all the scan lines in the band */

    linebuf = pcxinfo->buf->band + 2 * sizeof(int);
    for (py = 0; py < bandwidth; py++, linebuf += pcxinfo->bytewidth) {
        result = pcx256__readscanline(pcxinfo, linebuf);
        if (result < NOERROR) return result;
    }

    return NOERROR;
}

static int pcx256__readscanline(const pcxinfo_t *pcxinfo, byte far *linebuf)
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
            else while (run--) linebuf[n++] = c;
        } else linebuf[n++] = c;
    }

    return NOERROR;
}

void pcx256_setcolormap(const pcxinfo_t *pcxinfo)
{
    hsetallrgbpalette(0, pcxinfo->ncolors, pcxinfo->palette);
}
