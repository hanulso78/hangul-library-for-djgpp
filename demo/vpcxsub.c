/*
 *      File VPCXSUB.C
 *      PCX Subroutines
 *      '94.1.25-29
 *      '96.3.17-18
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <string.h>

#include "vpcx.h"


int _pcxbandwidth = 20;


int pcx_checkfile(pcxinfo_t *pcxinfo, char *filename)
{
    int result;

    result = pcx__openfile(pcxinfo, filename);
    if (pcxinfo->fp != NULL) fclose(pcxinfo->fp);

    return result;
}

int pcx__openfile(pcxinfo_t *pcxinfo, char *filename)
{
    byte id;
    pcxheader_t header;

    /* Open the PCX file */

    pcxinfo->fp = fopen(filename, "rb");
    if (pcxinfo->fp == NULL) return ERR_PCX_NOTFOUND;

    /* Read the PCX header */

    if (fread(&header, 1, sizeof(pcxheader_t), pcxinfo->fp) !=
        sizeof(pcxheader_t))
        return ERR_PCX_READERROR;

    /* Check existence of palette information */

    fseek(pcxinfo->fp, -((int)sizeof(pcxinfo->palette) + 1), SEEK_END);
    id = fgetc(pcxinfo->fp);
    fseek(pcxinfo->fp, sizeof(pcxheader_t), SEEK_SET);

    /* Configure the PCX information structure */

    pcxinfo->ispcx = (bool)(header.manufacturer == 10 &&
                            header.encoding == 1);
    pcxinfo->isplanar = (bool)(header.bits_per_pixel == 1);
    pcxinfo->ispacked = (bool)(header.nplanes == 1);
    pcxinfo->ispalette = (bool)(header.version == 2 || header.version == 5);

    pcxinfo->bpp = header.bits_per_pixel * header.nplanes;
    pcxinfo->ncolors = 1 << pcxinfo->bpp;
    pcxinfo->xsize = header.xmax - header.xmin + 1;
    pcxinfo->ysize = header.ymax - header.ymin + 1;
    pcxinfo->bytewidth = (pcxinfo->ncolors == 256) ? pcxinfo->xsize :
                         (pcxinfo->xsize + 7) / 8;
    pcxinfo->bpl = (pcxinfo->ncolors == 16 && pcxinfo->ispacked) ?
                   pcxinfo->bytewidth : header.bytes_per_line;
    pcxinfo->totalbytes = header.bytes_per_line * header.nplanes;
    memcpy(pcxinfo->palette, header.colormap, sizeof(header.colormap));

    /* Check to make sure it's a valid PCX file */

    if (!pcxinfo->ispcx)
        return ERR_PCX_INVALIDFILE;

    if (pcxinfo->ncolors != 16 && pcxinfo->ncolors != 256)
        return ERR_PCX_INVALIDCOLOR;

    if (!pcxinfo->isplanar && !pcxinfo->ispacked)
        return ERR_PCX_INVALIDFORMAT;

    if (pcxinfo->ncolors == 256 && (!pcxinfo->ispacked || id != 12))
        return ERR_PCX_INVALIDFORMAT;

    return NOERROR;
}

int pcx_closefile(pcxinfo_t *pcxinfo)
{
    if (pcxinfo->buf->band != NULL) farfree(pcxinfo->buf->band);
    if (pcxinfo->buf->line != NULL) farfree(pcxinfo->buf->line);
    if (pcxinfo->buf->extra != NULL) farfree(pcxinfo->buf->extra);
    if (pcxinfo->buf != NULL) free(pcxinfo->buf);
    if (pcxinfo->fp != NULL)
        if (fclose(pcxinfo->fp) == EOF) return ERR_PCX_ERROR;

    return NOERROR;
}

int pcx_getwhite(const pcxinfo_t *pcxinfo)
{
    int colornum, curgray, maxgray = 0, white = 0;
    const uchar *rgb;

    /* Search the brightest color */

    for (colornum = 0; colornum < pcxinfo->ncolors; colornum++) {
        rgb = (const uchar *)pcxinfo->palette[colornum];
        curgray = (rgb[0] * 30 + rgb[1] * 59 + rgb[2] * 11) / 100;
        if (curgray > maxgray) maxgray = curgray, white = colornum;
    }

    return white;
}

int pcx_getblack(const pcxinfo_t *pcxinfo)
{
    int colornum, curgray, mingray = 255, black = 0;
    const uchar *rgb;

    /* Search the darkest color */

    for (colornum = 0; colornum < pcxinfo->ncolors; colornum++) {
        rgb = (const uchar *)pcxinfo->palette[colornum];
        curgray = (rgb[0] * 30 + rgb[1] * 59 + rgb[2] * 11) / 100;
        if (curgray < mingray) mingray = curgray, black = colornum;
    }

    return black;
}

char *pcx_geterrormsg(int errcode)
{
    switch (errcode) {
    case NOERROR:
        return "No error";
    case ERR_PCX_ERROR:
        return "PCX error";
    case ERR_PCX_NOTFOUND:
        return "File not found";
    case ERR_PCX_READERROR:
        return "File reading error";
    case ERR_PCX_INVALIDFILE:
        return "This is not a PCX file";
    case ERR_PCX_OUTOFMEM:
        return "Out of memory";
    case ERR_PCX_INVALIDCOLOR:
        return "This is not a 16/256 color PCX file";
    case ERR_PCX_INVALIDFORMAT:
        return "This is not valid PCX format";
    case ERR_PCX_UNEXPECTEDEOF:
        return "Unexpected eof-of-file error";
    case ERR_PCX_DECODINGERROR:
        return "Decoding error(invalid encoding)";
    default:
        return "Not a PCX error!";
    }
}
