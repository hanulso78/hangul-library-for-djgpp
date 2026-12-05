/*
 *      File HANLINK.H
 *      Device Linkers & Link Tables
 *      '91.2.13,16-17, 3.19, 5.8, 7.12, 8.26, 11.1, 12.26-27
 *      '92.1.25, 2.5, 5.22, 12.22
 *      '93.3.3-4,11, 7.25, 10.23-24
 *      '94.8.21, 11.8,13,20,24
 *      '95.3.12,18-19, 5.16
 *      '96.1.26
 *      Written by Inkeon Lim
 */


#ifndef _HANLINK_H_
#define _HANLINK_H_

#ifndef _TYPEDEFS_H_
    #include "typedefs.h"
#endif


/** Type definition ********************************************************/

typedef void (far *linkerptr_t)(void);


/** Macro constants ********************************************************/

/* Pre-defined link tables to link ALL devices */

#define FIXRESMODE_HANDETECT_ALL     _stdhan_HGCEGA_all_link
#define FIXRESMODE_HANHGC_ALL        _stdhan_HGC_all_link
#define FIXRESMODE_HANVGA640X400_ALL _stdhan_EGA_all_link

#define STDMODE_HANDETECT_ALL   _stdhan_HGCEGA_all_link
#define STDMODE_HANHGC_ALL      _stdhan_HGC_all_link
#define STDMODE_HANEGA_ALL      _stdhan_EGA_all_link
#define STDMODE_HANVGA_ALL      _stdhan_EGA_all_link
#define STDMODE_HANVGA320HI_ALL _stdhan_V32_all_link
#define STDMODE_HANCGA_ALL      _stdhan_CGA_all_link

#define BGIMODE_HANDETECT_ALL   _bgihan_HGCEGA_all_link
#define BGIMODE_HANHGC_ALL      _bgihan_HGC_all_link
#define BGIMODE_HANEGA_ALL      _bgihan_EGA_all_link
#define BGIMODE_HANVGA_ALL      _bgihan_EGA_all_link
#define BGIMODE_HANVGA320HI_ALL _bgihan_V32_all_link
#define BGIMODE_HANCGA_ALL      _bgihan_CGA_all_link

#define HIRESSTDMODE_HANSVGA640X400HI_ALL _hiresstdhan_VGA_all_link
#define HIRESSTDMODE_HANSVGA640HI_ALL     _hiresstdhan_VGA_all_link
#define HIRESSTDMODE_HANSVGA800LO_ALL     _hiresstdhan_EGA_all_link
#define HIRESSTDMODE_HANSVGA800HI_ALL     _hiresstdhan_VGA_all_link
#define HIRESSTDMODE_HANSVGA1024LO_ALL    _hiresstdhan_E1K_all_link
#define HIRESSTDMODE_HANSVGA1024HI_ALL    _hiresstdhan_VGA_all_link
#define HIRESSTDMODE_HANSVGA1280LO_ALL    _hiresstdhan_E1K_all_link
#define HIRESSTDMODE_HANSVGA1280HI_ALL    _hiresstdhan_VGA_all_link

#define HIRESBGIMODE_HANSVGA640X400HI_ALL _hiresbgihan_VGA_all_link
#define HIRESBGIMODE_HANSVGA640HI_ALL     _hiresbgihan_VGA_all_link
#define HIRESBGIMODE_HANSVGA800LO_ALL     _hiresbgihan_EGA_all_link
#define HIRESBGIMODE_HANSVGA800HI_ALL     _hiresbgihan_VGA_all_link
#define HIRESBGIMODE_HANSVGA1024LO_ALL    _hiresbgihan_E1K_all_link
#define HIRESBGIMODE_HANSVGA1024HI_ALL    _hiresbgihan_VGA_all_link
#define HIRESBGIMODE_HANSVGA1280LO_ALL    _hiresbgihan_E1K_all_link
#define HIRESBGIMODE_HANSVGA1280HI_ALL    _hiresbgihan_VGA_all_link

#define HICOLSTDMODE_HANHICOL640LO_ALL  _hicolstdhan_HIC_all_link
#define HICOLSTDMODE_HANHICOL640HI_ALL  _hicolstdhan_HIC_all_link
#define HICOLSTDMODE_HANHICOL800LO_ALL  _hicolstdhan_HIC_all_link
#define HICOLSTDMODE_HANHICOL800HI_ALL  _hicolstdhan_HIC_all_link
#define HICOLSTDMODE_HANHICOL1024LO_ALL _hicolstdhan_HIC_all_link
#define HICOLSTDMODE_HANHICOL1024HI_ALL _hicolstdhan_HIC_all_link
#define HICOLSTDMODE_HANHICOL1280LO_ALL _hicolstdhan_HIC_all_link
#define HICOLSTDMODE_HANHICOL1280HI_ALL _hicolstdhan_HIC_all_link

#define HICOLBGIMODE_HANHICOL640LO_ALL  _hicolbgihan_HIC_all_link
#define HICOLBGIMODE_HANHICOL640HI_ALL  _hicolbgihan_HIC_all_link
#define HICOLBGIMODE_HANHICOL800LO_ALL  _hicolbgihan_HIC_all_link
#define HICOLBGIMODE_HANHICOL800HI_ALL  _hicolbgihan_HIC_all_link
#define HICOLBGIMODE_HANHICOL1024LO_ALL _hicolbgihan_HIC_all_link
#define HICOLBGIMODE_HANHICOL1024HI_ALL _hicolbgihan_HIC_all_link
#define HICOLBGIMODE_HANHICOL1280LO_ALL _hicolbgihan_HIC_all_link
#define HICOLBGIMODE_HANHICOL1280HI_ALL _hicolbgihan_HIC_all_link

#define TRUESTDMODE_HANTRUE640LO_ALL  _truestdhan_TRC_all_link
#define TRUESTDMODE_HANTRUE640HI_ALL  _truestdhan_XTR_all_link
#define TRUESTDMODE_HANTRUE800LO_ALL  _truestdhan_TRC_all_link
#define TRUESTDMODE_HANTRUE800HI_ALL  _truestdhan_XTR_all_link
#define TRUESTDMODE_HANTRUE1024LO_ALL _truestdhan_TRC_all_link
#define TRUESTDMODE_HANTRUE1024HI_ALL _truestdhan_XTR_all_link
#define TRUESTDMODE_HANTRUE1280LO_ALL _truestdhan_TRC_all_link
#define TRUESTDMODE_HANTRUE1280HI_ALL _truestdhan_XTR_all_link

#define TRUEBGIMODE_HANTRUE640LO_ALL  _truebgihan_TRC_all_link
#define TRUEBGIMODE_HANTRUE640HI_ALL  _truebgihan_XTR_all_link
#define TRUEBGIMODE_HANTRUE800LO_ALL  _truebgihan_TRC_all_link
#define TRUEBGIMODE_HANTRUE800HI_ALL  _truebgihan_XTR_all_link
#define TRUEBGIMODE_HANTRUE1024LO_ALL _truebgihan_TRC_all_link
#define TRUEBGIMODE_HANTRUE1024HI_ALL _truebgihan_XTR_all_link
#define TRUEBGIMODE_HANTRUE1280LO_ALL _truebgihan_TRC_all_link
#define TRUEBGIMODE_HANTRUE1280HI_ALL _truebgihan_XTR_all_link

#define XMODE_HANXMODE320X200_ALL _xhan_XMD_all_link
#define XMODE_HANXMODE320X240_ALL _xhan_XMD_all_link
#define XMODE_HANXMODE320X400_ALL _xhan_XMD_all_link
#define XMODE_HANXMODE360X200_ALL _xhan_XMD_all_link
#define XMODE_HANXMODE360X240_ALL _xhan_XMD_all_link
#define XMODE_HANXMODE360X400_ALL _xhan_XMD_all_link
#define XMODE_HANXMODE376X282_ALL _xhan_XMD_all_link
#define XMODE_HANXMODE376X308_ALL _xhan_XMD_all_link

/* Pre-defined link tables to link devices only for TEXT EMULation */

#define FIXRESMODE_HANDETECT_TEXTEMUL     _stdhan_HGCEGA_textemul_link
#define FIXRESMODE_HANHGC_TEXTEMUL        _stdhan_HGC_textemul_link
#define FIXRESMODE_HANVGA640X400_TEXTEMUL _stdhan_EGA_textemul_link

#define STDMODE_HANDETECT_TEXTEMUL   _stdhan_HGCEGA_textemul_link
#define STDMODE_HANHGC_TEXTEMUL      _stdhan_HGC_textemul_link
#define STDMODE_HANEGA_TEXTEMUL      _stdhan_EGA_textemul_link
#define STDMODE_HANVGA_TEXTEMUL      _stdhan_EGA_textemul_link
#define STDMODE_HANVGA320HI_TEXTEMUL _stdhan_V32_textemul_link
#define STDMODE_HANCGA_TEXTEMUL      _stdhan_CGA_textemul_link

#define BGIMODE_HANDETECT_TEXTEMUL   _bgihan_HGCEGA_textemul_link
#define BGIMODE_HANHGC_TEXTEMUL      _bgihan_HGC_textemul_link
#define BGIMODE_HANEGA_TEXTEMUL      _bgihan_EGA_textemul_link
#define BGIMODE_HANVGA_TEXTEMUL      _bgihan_EGA_textemul_link
#define BGIMODE_HANVGA320HI_TEXTEMUL _bgihan_V32_textemul_link
#define BGIMODE_HANCGA_TEXTEMUL      _bgihan_CGA_textemul_link

#define HIRESSTDMODE_HANSVGA640X400HI_TEXTEMUL _hiresstdhan_VGA_textemul_link
#define HIRESSTDMODE_HANSVGA640HI_TEXTEMUL     _hiresstdhan_VGA_textemul_link
#define HIRESSTDMODE_HANSVGA800LO_TEXTEMUL     _hiresstdhan_EGA_textemul_link
#define HIRESSTDMODE_HANSVGA800HI_TEXTEMUL     _hiresstdhan_VGA_textemul_link
#define HIRESSTDMODE_HANSVGA1024LO_TEXTEMUL    _hiresstdhan_E1K_textemul_link
#define HIRESSTDMODE_HANSVGA1024HI_TEXTEMUL    _hiresstdhan_VGA_textemul_link
#define HIRESSTDMODE_HANSVGA1280LO_TEXTEMUL    _hiresstdhan_E1K_textemul_link
#define HIRESSTDMODE_HANSVGA1280HI_TEXTEMUL    _hiresstdhan_VGA_textemul_link

#define HIRESBGIMODE_HANSVGA640X400HI_TEXTEMUL _hiresbgihan_VGA_textemul_link
#define HIRESBGIMODE_HANSVGA640HI_TEXTEMUL     _hiresbgihan_VGA_textemul_link
#define HIRESBGIMODE_HANSVGA800LO_TEXTEMUL     _hiresbgihan_EGA_textemul_link
#define HIRESBGIMODE_HANSVGA800HI_TEXTEMUL     _hiresbgihan_VGA_textemul_link
#define HIRESBGIMODE_HANSVGA1024LO_TEXTEMUL    _hiresstdhan_E1K_textemul_link
#define HIRESBGIMODE_HANSVGA1024HI_TEXTEMUL    _hiresbgihan_VGA_textemul_link
#define HIRESBGIMODE_HANSVGA1280LO_TEXTEMUL    _hiresstdhan_E1K_textemul_link
#define HIRESBGIMODE_HANSVGA1280HI_TEXTEMUL    _hiresbgihan_VGA_textemul_link

#define HICOLSTDMODE_HANHICOL640LO_TEXTEMUL  _hicolstdhan_HIC_textemul_link
#define HICOLSTDMODE_HANHICOL640HI_TEXTEMUL  _hicolstdhan_HIC_textemul_link
#define HICOLSTDMODE_HANHICOL800LO_TEXTEMUL  _hicolstdhan_HIC_textemul_link
#define HICOLSTDMODE_HANHICOL800HI_TEXTEMUL  _hicolstdhan_HIC_textemul_link
#define HICOLSTDMODE_HANHICOL1024LO_TEXTEMUL _hicolstdhan_HIC_textemul_link
#define HICOLSTDMODE_HANHICOL1024HI_TEXTEMUL _hicolstdhan_HIC_textemul_link
#define HICOLSTDMODE_HANHICOL1280LO_TEXTEMUL _hicolstdhan_HIC_textemul_link
#define HICOLSTDMODE_HANHICOL1280HI_TEXTEMUL _hicolstdhan_HIC_textemul_link

#define HICOLBGIMODE_HANHICOL640LO_TEXTEMUL  _hicolbgihan_HIC_textemul_link
#define HICOLBGIMODE_HANHICOL640HI_TEXTEMUL  _hicolbgihan_HIC_textemul_link
#define HICOLBGIMODE_HANHICOL800LO_TEXTEMUL  _hicolbgihan_HIC_textemul_link
#define HICOLBGIMODE_HANHICOL800HI_TEXTEMUL  _hicolbgihan_HIC_textemul_link
#define HICOLBGIMODE_HANHICOL1024LO_TEXTEMUL _hicolbgihan_HIC_textemul_link
#define HICOLBGIMODE_HANHICOL1024HI_TEXTEMUL _hicolbgihan_HIC_textemul_link
#define HICOLBGIMODE_HANHICOL1280LO_TEXTEMUL _hicolbgihan_HIC_textemul_link
#define HICOLBGIMODE_HANHICOL1280HI_TEXTEMUL _hicolbgihan_HIC_textemul_link

#define TRUESTDMODE_HANTRUE640LO_TEXTEMUL  _truestdhan_TRC_textemul_link
#define TRUESTDMODE_HANTRUE640HI_TEXTEMUL  _truestdhan_XTR_textemul_link
#define TRUESTDMODE_HANTRUE800LO_TEXTEMUL  _truestdhan_TRC_textemul_link
#define TRUESTDMODE_HANTRUE800HI_TEXTEMUL  _truestdhan_XTR_textemul_link
#define TRUESTDMODE_HANTRUE1024LO_TEXTEMUL _truestdhan_TRC_textemul_link
#define TRUESTDMODE_HANTRUE1024HI_TEXTEMUL _truestdhan_XTR_textemul_link
#define TRUESTDMODE_HANTRUE1280LO_TEXTEMUL _truestdhan_TRC_textemul_link
#define TRUESTDMODE_HANTRUE1280HI_TEXTEMUL _truestdhan_XTR_textemul_link

#define TRUEBGIMODE_HANTRUE640LO_TEXTEMUL  _truebgihan_TRC_textemul_link
#define TRUEBGIMODE_HANTRUE640HI_TEXTEMUL  _truebgihan_XTR_textemul_link
#define TRUEBGIMODE_HANTRUE800LO_TEXTEMUL  _truebgihan_TRC_textemul_link
#define TRUEBGIMODE_HANTRUE800HI_TEXTEMUL  _truebgihan_XTR_textemul_link
#define TRUEBGIMODE_HANTRUE1024LO_TEXTEMUL _truebgihan_TRC_textemul_link
#define TRUEBGIMODE_HANTRUE1024HI_TEXTEMUL _truebgihan_XTR_textemul_link
#define TRUEBGIMODE_HANTRUE1280LO_TEXTEMUL _truebgihan_TRC_textemul_link
#define TRUEBGIMODE_HANTRUE1280HI_TEXTEMUL _truebgihan_XTR_textemul_link

#define XMODE_HANXMODE320X200_TEXTEMUL _xhan_XMD_textemul_link
#define XMODE_HANXMODE320X240_TEXTEMUL _xhan_XMD_textemul_link
#define XMODE_HANXMODE320X400_TEXTEMUL _xhan_XMD_textemul_link
#define XMODE_HANXMODE360X200_TEXTEMUL _xhan_XMD_textemul_link
#define XMODE_HANXMODE360X240_TEXTEMUL _xhan_XMD_textemul_link
#define XMODE_HANXMODE360X400_TEXTEMUL _xhan_XMD_textemul_link
#define XMODE_HANXMODE376X282_TEXTEMUL _xhan_XMD_textemul_link
#define XMODE_HANXMODE376X308_TEXTEMUL _xhan_XMD_textemul_link


/** Functions declarations *************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* An overall device linker to link connectors listed in the link table */

void far linkhan(linkerptr_t far *linktable);

/* Device linkers to link all connectors of the specified mode */

void far LINK_CGA_all(void);
void far LINK_HGC_all(void);
void far LINK_EGA_all(void);
void far LINK_V32_all(void);
void far LINK_E1K_all(void);
void far LINK_VGA_all(void);
void far LINK_HIC_all(void);
void far LINK_TRC_all(void);
void far LINK_XTR_all(void);
void far LINK_XMD_all(void);

/* Device linkers for CGA connectors */

void far LINK_CGA_hbackscroll(void);
void far LINK_CGA_hclrscr(void);
void far LINK_CGA_hgetimage(void);
void far LINK_CGA_hgetpixel(void);
void far LINK_CGA_hhline(void);
void far LINK_CGA_hloadregs(void);
void far LINK_CGA_hputfont12x24(void);
void far LINK_CGA_hputfont16nx16m(void);
void far LINK_CGA_hputfont16x16(void);
void far LINK_CGA_hputfont24x24(void);
void far LINK_CGA_hputfont8nx16m(void);
void far LINK_CGA_hputfont8x16(void);
void far LINK_CGA_hputimage(void);
void far LINK_CGA_hputORfont12x24(void);
void far LINK_CGA_hputORfont16nx16m(void);
void far LINK_CGA_hputORfont16x16(void);
void far LINK_CGA_hputORfont24x24(void);
void far LINK_CGA_hputORfont8nx16m(void);
void far LINK_CGA_hputORfont8x16(void);
void far LINK_CGA_hputpixel(void);
void far LINK_CGA_hputsprite(void);
void far LINK_CGA_hsaveregs(void);
void far LINK_CGA_hscroll(void);
void far LINK_CGA_hvline(void);

/* Device linkers for HGC connectors */

void far LINK_HGC_hbackscroll(void);
void far LINK_HGC_hclrscr(void);
void far LINK_HGC_hgetimage(void);
void far LINK_HGC_hgetpixel(void);
void far LINK_HGC_hhline(void);
void far LINK_HGC_hloadregs(void);
void far LINK_HGC_hputfont12x24(void);
void far LINK_HGC_hputfont16nx16m(void);
void far LINK_HGC_hputfont16x16(void);
void far LINK_HGC_hputfont24x24(void);
void far LINK_HGC_hputfont8nx16m(void);
void far LINK_HGC_hputfont8x16(void);
void far LINK_HGC_hputimage(void);
void far LINK_HGC_hputORfont12x24(void);
void far LINK_HGC_hputORfont16nx16m(void);
void far LINK_HGC_hputORfont16x16(void);
void far LINK_HGC_hputORfont24x24(void);
void far LINK_HGC_hputORfont8nx16m(void);
void far LINK_HGC_hputORfont8x16(void);
void far LINK_HGC_hputpixel(void);
void far LINK_HGC_hputsprite(void);
void far LINK_HGC_hsaveregs(void);
void far LINK_HGC_hscroll(void);
void far LINK_HGC_hvline(void);

/* Device linkers for EGA connectors */

void far LINK_EGA_hbackscroll(void);
void far LINK_EGA_hclrscr(void);
void far LINK_EGA_hgetimage(void);
void far LINK_EGA_hgetpixel(void);
void far LINK_EGA_hhline(void);
void far LINK_EGA_hloadregs(void);
void far LINK_EGA_hputfont12x24(void);
void far LINK_EGA_hputfont16nx16m(void);
void far LINK_EGA_hputfont16x16(void);
void far LINK_EGA_hputfont24x24(void);
void far LINK_EGA_hputfont8nx16m(void);
void far LINK_EGA_hputfont8x16(void);
void far LINK_EGA_hputimage(void);
void far LINK_EGA_hputORfont12x24(void);
void far LINK_EGA_hputORfont16nx16m(void);
void far LINK_EGA_hputORfont16x16(void);
void far LINK_EGA_hputORfont24x24(void);
void far LINK_EGA_hputORfont8nx16m(void);
void far LINK_EGA_hputORfont8x16(void);
void far LINK_EGA_hputpixel(void);
void far LINK_EGA_hputsprite(void);
void far LINK_EGA_hsaveregs(void);
void far LINK_EGA_hscroll(void);
void far LINK_EGA_hvline(void);

/* Device linkers for V32 connectors */

void far LINK_V32_hbackscroll(void);
void far LINK_V32_hclrscr(void);
void far LINK_V32_hgetimage(void);
void far LINK_V32_hgetpixel(void);
void far LINK_V32_hhline(void);
void far LINK_V32_hloadregs(void);
void far LINK_V32_hputfont12x24(void);
void far LINK_V32_hputfont16nx16m(void);
void far LINK_V32_hputfont16x16(void);
void far LINK_V32_hputfont24x24(void);
void far LINK_V32_hputfont8nx16m(void);
void far LINK_V32_hputfont8x16(void);
void far LINK_V32_hputimage(void);
void far LINK_V32_hputORfont12x24(void);
void far LINK_V32_hputORfont16nx16m(void);
void far LINK_V32_hputORfont16x16(void);
void far LINK_V32_hputORfont24x24(void);
void far LINK_V32_hputORfont8nx16m(void);
void far LINK_V32_hputORfont8x16(void);
void far LINK_V32_hputpixel(void);
void far LINK_V32_hputsprite(void);
void far LINK_V32_hsaveregs(void);
void far LINK_V32_hscroll(void);
void far LINK_V32_hvline(void);

/* Device linkers for E1K connectors */

void far LINK_E1K_hbackscroll(void);
void far LINK_E1K_hclrscr(void);
void far LINK_E1K_hgetimage(void);
void far LINK_E1K_hgetpixel(void);
void far LINK_E1K_hhline(void);
void far LINK_E1K_hloadregs(void);
void far LINK_E1K_hputfont12x24(void);
void far LINK_E1K_hputfont16nx16m(void);
void far LINK_E1K_hputfont16x16(void);
void far LINK_E1K_hputfont24x24(void);
void far LINK_E1K_hputfont8nx16m(void);
void far LINK_E1K_hputfont8x16(void);
void far LINK_E1K_hputimage(void);
void far LINK_E1K_hputORfont12x24(void);
void far LINK_E1K_hputORfont16nx16m(void);
void far LINK_E1K_hputORfont16x16(void);
void far LINK_E1K_hputORfont24x24(void);
void far LINK_E1K_hputORfont8nx16m(void);
void far LINK_E1K_hputORfont8x16(void);
void far LINK_E1K_hputpixel(void);
void far LINK_E1K_hputsprite(void);
void far LINK_E1K_hsaveregs(void);
void far LINK_E1K_hscroll(void);
void far LINK_E1K_hvline(void);

/* Device linkers for VGA connectors */

void far LINK_VGA_hbackscroll(void);
void far LINK_VGA_hclrscr(void);
void far LINK_VGA_hgetimage(void);
void far LINK_VGA_hgetpixel(void);
void far LINK_VGA_hhline(void);
void far LINK_VGA_hloadregs(void);
void far LINK_VGA_hputfont12x24(void);
void far LINK_VGA_hputfont16nx16m(void);
void far LINK_VGA_hputfont16x16(void);
void far LINK_VGA_hputfont24x24(void);
void far LINK_VGA_hputfont8nx16m(void);
void far LINK_VGA_hputfont8x16(void);
void far LINK_VGA_hputimage(void);
void far LINK_VGA_hputORfont12x24(void);
void far LINK_VGA_hputORfont16nx16m(void);
void far LINK_VGA_hputORfont16x16(void);
void far LINK_VGA_hputORfont24x24(void);
void far LINK_VGA_hputORfont8nx16m(void);
void far LINK_VGA_hputORfont8x16(void);
void far LINK_VGA_hputpixel(void);
void far LINK_VGA_hputsprite(void);
void far LINK_VGA_hsaveregs(void);
void far LINK_VGA_hscroll(void);
void far LINK_VGA_hvline(void);

/* Device linkers for HIC connectors */

void far LINK_HIC_hbackscroll(void);
void far LINK_HIC_hclrscr(void);
void far LINK_HIC_hgetimage(void);
void far LINK_HIC_hgetpixel(void);
void far LINK_HIC_hhline(void);
void far LINK_HIC_hloadregs(void);
void far LINK_HIC_hputfont12x24(void);
void far LINK_HIC_hputfont16nx16m(void);
void far LINK_HIC_hputfont16x16(void);
void far LINK_HIC_hputfont24x24(void);
void far LINK_HIC_hputfont8nx16m(void);
void far LINK_HIC_hputfont8x16(void);
void far LINK_HIC_hputimage(void);
void far LINK_HIC_hputORfont12x24(void);
void far LINK_HIC_hputORfont16nx16m(void);
void far LINK_HIC_hputORfont16x16(void);
void far LINK_HIC_hputORfont24x24(void);
void far LINK_HIC_hputORfont8nx16m(void);
void far LINK_HIC_hputORfont8x16(void);
void far LINK_HIC_hputpixel(void);
void far LINK_HIC_hputsprite(void);
void far LINK_HIC_hsaveregs(void);
void far LINK_HIC_hscroll(void);
void far LINK_HIC_hvline(void);

/* Device linkers for TRC connectors */

void far LINK_TRC_hbackscroll(void);
void far LINK_TRC_hclrscr(void);
void far LINK_TRC_hgetimage(void);
void far LINK_TRC_hgetpixel(void);
void far LINK_TRC_hhline(void);
void far LINK_TRC_hloadregs(void);
void far LINK_TRC_hputfont12x24(void);
void far LINK_TRC_hputfont16nx16m(void);
void far LINK_TRC_hputfont16x16(void);
void far LINK_TRC_hputfont24x24(void);
void far LINK_TRC_hputfont8nx16m(void);
void far LINK_TRC_hputfont8x16(void);
void far LINK_TRC_hputimage(void);
void far LINK_TRC_hputORfont12x24(void);
void far LINK_TRC_hputORfont16nx16m(void);
void far LINK_TRC_hputORfont16x16(void);
void far LINK_TRC_hputORfont24x24(void);
void far LINK_TRC_hputORfont8nx16m(void);
void far LINK_TRC_hputORfont8x16(void);
void far LINK_TRC_hputpixel(void);
void far LINK_TRC_hputsprite(void);
void far LINK_TRC_hsaveregs(void);
void far LINK_TRC_hscroll(void);
void far LINK_TRC_hvline(void);

/* Device linkers for XTR connectors */

void far LINK_XTR_hbackscroll(void);
void far LINK_XTR_hclrscr(void);
void far LINK_XTR_hgetimage(void);
void far LINK_XTR_hgetpixel(void);
void far LINK_XTR_hhline(void);
void far LINK_XTR_hloadregs(void);
void far LINK_XTR_hputfont12x24(void);
void far LINK_XTR_hputfont16nx16m(void);
void far LINK_XTR_hputfont16x16(void);
void far LINK_XTR_hputfont24x24(void);
void far LINK_XTR_hputfont8nx16m(void);
void far LINK_XTR_hputfont8x16(void);
void far LINK_XTR_hputimage(void);
void far LINK_XTR_hputORfont12x24(void);
void far LINK_XTR_hputORfont16nx16m(void);
void far LINK_XTR_hputORfont16x16(void);
void far LINK_XTR_hputORfont24x24(void);
void far LINK_XTR_hputORfont8nx16m(void);
void far LINK_XTR_hputORfont8x16(void);
void far LINK_XTR_hputpixel(void);
void far LINK_XTR_hputsprite(void);
void far LINK_XTR_hsaveregs(void);
void far LINK_XTR_hscroll(void);
void far LINK_XTR_hvline(void);

/* Device linkers for XMD connectors */

void far LINK_XMD_hbackscroll(void);
void far LINK_XMD_hclrscr(void);
void far LINK_XMD_hgetimage(void);
void far LINK_XMD_hgetpixel(void);
void far LINK_XMD_hhline(void);
void far LINK_XMD_hloadregs(void);
void far LINK_XMD_hputfont12x24(void);
void far LINK_XMD_hputfont16nx16m(void);
void far LINK_XMD_hputfont16x16(void);
void far LINK_XMD_hputfont24x24(void);
void far LINK_XMD_hputfont8nx16m(void);
void far LINK_XMD_hputfont8x16(void);
void far LINK_XMD_hputimage(void);
void far LINK_XMD_hputORfont12x24(void);
void far LINK_XMD_hputORfont16nx16m(void);
void far LINK_XMD_hputORfont16x16(void);
void far LINK_XMD_hputORfont24x24(void);
void far LINK_XMD_hputORfont8nx16m(void);
void far LINK_XMD_hputORfont8x16(void);
void far LINK_XMD_hputpixel(void);
void far LINK_XMD_hputsprite(void);
void far LINK_XMD_hsaveregs(void);
void far LINK_XMD_hscroll(void);
void far LINK_XMD_hvline(void);

/* Device linkers for the connectors of the _BGIdriver switch module */

void far LINK_CGA_BGIdriver(void);
void far LINK_HGC_BGIdriver(void);
void far LINK_EGA_BGIdriver(void);
void far LINK_V32_BGIdriver(void);

/* Device linkers for the connectors of the _SVGABGIdriver switch module */

void far LINK_EGA_SVGABGIdriver(void);
void far LINK_E1K_SVGABGIdriver(void);
void far LINK_VGA_SVGABGIdriver(void);
void far LINK_HIC_SVGABGIdriver(void);
void far LINK_TRC_SVGABGIdriver(void);
void far LINK_XTR_SVGABGIdriver(void);

/* Linkers to connect all SVGA informations */

void far LINK_SVGA_all(void);      /* For 16/256 color modes  */
void far LINK_HICOL_all(void);     /* For 32K/64K color modes */
void far LINK_TRUECOL_all(void);   /* For 16M color modes     */
void far LINK_XTRUECOL_all(void);  /* For 32M color modes     */

#ifdef __cplusplus
}
#endif


/** External variables *****************************************************/

/* Pre-defined link tables to link ALL devices */

extern linkerptr_t _stdhan_HGCEGA_all_link[];
extern linkerptr_t _stdhan_CGA_all_link[];
extern linkerptr_t _stdhan_HGC_all_link[];
extern linkerptr_t _stdhan_EGA_all_link[];
extern linkerptr_t _stdhan_V32_all_link[];

extern linkerptr_t _bgihan_HGCEGA_all_link[];
extern linkerptr_t _bgihan_CGA_all_link[];
extern linkerptr_t _bgihan_HGC_all_link[];
extern linkerptr_t _bgihan_EGA_all_link[];
extern linkerptr_t _bgihan_V32_all_link[];

extern linkerptr_t _hiresstdhan_EGA_all_link[];
extern linkerptr_t _hiresstdhan_E1K_all_link[];
extern linkerptr_t _hiresstdhan_VGA_all_link[];

extern linkerptr_t _hiresbgihan_EGA_all_link[];
extern linkerptr_t _hiresbgihan_E1K_all_link[];
extern linkerptr_t _hiresbgihan_VGA_all_link[];

extern linkerptr_t _hicolstdhan_HIC_all_link[];

extern linkerptr_t _hicolbgihan_HIC_all_link[];

extern linkerptr_t _truestdhan_TRC_all_link[];
extern linkerptr_t _truestdhan_XTR_all_link[];

extern linkerptr_t _truebgihan_TRC_all_link[];
extern linkerptr_t _truebgihan_XTR_all_link[];

extern linkerptr_t _xhan_XMD_all_link[];

/* Pre-defined link tables to link devices only for TEXT EMULation */

extern linkerptr_t _stdhan_HGCEGA_textemul_link[];
extern linkerptr_t _stdhan_CGA_textemul_link[];
extern linkerptr_t _stdhan_HGC_textemul_link[];
extern linkerptr_t _stdhan_EGA_textemul_link[];
extern linkerptr_t _stdhan_V32_textemul_link[];

extern linkerptr_t _bgihan_HGCEGA_textemul_link[];
extern linkerptr_t _bgihan_CGA_textemul_link[];
extern linkerptr_t _bgihan_HGC_textemul_link[];
extern linkerptr_t _bgihan_EGA_textemul_link[];
extern linkerptr_t _bgihan_V32_textemul_link[];

extern linkerptr_t _hiresstdhan_EGA_textemul_link[];
extern linkerptr_t _hiresstdhan_E1K_textemul_link[];
extern linkerptr_t _hiresstdhan_VGA_textemul_link[];

extern linkerptr_t _hiresbgihan_EGA_textemul_link[];
extern linkerptr_t _hiresbgihan_E1K_textemul_link[];
extern linkerptr_t _hiresbgihan_VGA_textemul_link[];

extern linkerptr_t _hicolstdhan_HIC_textemul_link[];

extern linkerptr_t _hicolbgihan_HIC_textemul_link[];

extern linkerptr_t _truestdhan_TRC_textemul_link[];
extern linkerptr_t _truestdhan_XTR_textemul_link[];

extern linkerptr_t _truebgihan_TRC_textemul_link[];
extern linkerptr_t _truebgihan_XTR_textemul_link[];

extern linkerptr_t _xhan_XMD_textemul_link[];

#endif
