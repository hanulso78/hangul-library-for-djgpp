/*
 *      File HANSVGA.H
 *      A header on Super VGA Chips
 *      '93.3.4-11,17,24, 5.1, 7.13
 *      '94.2.8, 8.7,12-14,19,23-24,27-28,31, 9.3-4, 10.31, 11.1-2,6-7
 *      '95.1.3, 6.28-29
 *      '96.1.8, 8.24,27-28
 *      Written by Inkeon Lim
 */


#ifndef _HANSVGA_H_
#define _HANSVGA_H_

#ifndef _TYPEDEFS_H_
    #include "typedefs.h"
#endif


/** Macro constants ********************************************************/

/* ID of Super VGA families */

#define SVGA_UNKNOWN     0  /* Unknown family              */
#define SVGA_VESA        1  /* VESA                        */
#define SVGA_ARK         2  /* ARK Logic, Inc.             */
#define SVGA_ATI18800    3  /* ATI Technologies Inc.       */
#define SVGA_ATI28800    4  /* ATI Technologies Inc.       */
#define SVGA_ATI68800    5  /* ATI Technologies Inc.       */
#define SVGA_AVGA        6  /* Acumos Inc.                 */
#define SVGA_CLGD5X0     7  /* Cirrus Logic, Inc.          */
#define SVGA_CLGD54XX    8  /* Cirrus Logic, Inc.          */
#define SVGA_CLGD64XX    9  /* Cirrus Logic, Inc.          */
#define SVGA_ET3000     10  /* Tseng Laboratories, Inc.    */
#define SVGA_ET4000AX   11  /* Tseng Labs, Inc.            */
#define SVGA_ET4000W32  12  /* Tseng Labs, Inc.            */
#define SVGA_KS82C605   13  /* Samsung Semiconductor, Inc. */
#define SVGA_M3121      14  /* Acer Inc.                   */
#define SVGA_OTI08X     15  /* Oak Technology, Inc.        */
#define SVGA_OTI0X7     16  /* Oak Technology, Inc.        */
#define SVGA_RTG310X    17  /* Realtek                     */
#define SVGA_TVGA8800BR 18  /* Trident Microsystems, Inc.  */
#define SVGA_TVGA8800CS 19  /* Trident Microsystems, Inc.  */
#define SVGA_TVGA8900   20  /* Trident Microsystems, Inc.  */
#define SVGA_WD90C00    21  /* Western Digital Corporation */
#define SVGA_WD90CXX    22  /* Western Digital Corporation */
#define SVGA_USER       90  /* User board                  */

/* ID of Super VGA chips */

#define SVGACHIP_UNKNOWN 0  /* Unknown chip */

#define SVGACHIP_VESA 1000  /* VESA */

#define SVGACHIP_ARK1000VL 1100  /* ARK1000VL */

#define SVGACHIP_ATI18800   1200  /* 18800,   VGAWONDER V3       */
#define SVGACHIP_ATI18800_1 1210  /* 18800-1, VGAWONDER V4/V5    */
#define SVGACHIP_ATI28800_2 1211  /* 28800-2, VGAWONDER+ (V6)    */
#define SVGACHIP_ATI28800_4 1213  /* 28800-4, VGAWONDER (1MB)    */
#define SVGACHIP_ATI28800_5 1214  /* 28800-5, VGAWONDER (1MB)/XL */
#define SVGACHIP_ATI28800_6 1215  /* 28800-6, VGAWONDER XL24     */
#define SVGACHIP_ATI68800_3 1220  /* ATI68800-3(mach32)          */
#define SVGACHIP_ATI68800_6 1221  /* ATI68800-6(mach32)          */
#define SVGACHIP_ATI68800LX 1222  /* ATI68800LX(mach32)          */
#define SVGACHIP_ATI68800AX 1223  /* ATI68800AX(mach32)          */
#define SVGACHIP_ATI68800DX 1224  /* ATI68800DX(mach32)          */
#define SVGACHIP_ATI88800GX 1230  /* ATI88800GX(mach64)          */
#define SVGACHIP_ATI88800CX 1231  /* ATI88800CX(mach64)          */

#define SVGACHIP_AVGA2 1300  /* AVGA2 */

#define SVGACHIP_CLGD5X0    1400  /* CL-GD510/520     */
#define SVGACHIP_CLGD6X0    1401  /* CL-GD610/620     */
#define SVGACHIP_CLGD5410   1410  /* CL-GD5410        */
#define SVGACHIP_CLGD6410   1411  /* CL-GD6410        */
#define SVGACHIP_CLGD6412   1412  /* CL-GD6412        */
#define SVGACHIP_CLGD6416   1413  /* CL-GD6416        */
#define SVGACHIP_CLGD6420   1414  /* CL-GD6420        */
#define SVGACHIP_CLGD6440   1415  /* CL-GD6440        */
#define SVGACHIP_CLGD5401   1420  /* CL-GD5401(AVGA1) */
#define SVGACHIP_CLGD5402   1421  /* CL-GD5402(AVGA2) */
#define SVGACHIP_CLGD5402r1 1422  /* CL-GD5402r1      */
#define SVGACHIP_CLGD5420   1423  /* CL-GD5420        */
#define SVGACHIP_CLGD5420r1 1424  /* CL-GD5420r1      */
#define SVGACHIP_CLGD5422   1425  /* CL-GD5422        */
#define SVGACHIP_CLGD5424   1426  /* CL-GD5424        */
#define SVGACHIP_CLGD5425   1427  /* CL-GD5425        */
#define SVGACHIP_CLGD5426   1428  /* CL-GD5426        */
#define SVGACHIP_CLGD5428   1429  /* CL-GD5428        */
#define SVGACHIP_CLGD5429   1430  /* CL-GD5429        */
#define SVGACHIP_CLGD6205   1440  /* CL-GD6205        */
#define SVGACHIP_CLGD6215   1441  /* CL-GD6215        */
#define SVGACHIP_CLGD6225   1442  /* CL-GD6225        */
#define SVGACHIP_CLGD6235   1443  /* CL-GD6235        */
#define SVGACHIP_CLGD6245   1444  /* CL-GD6245        */
#define SVGACHIP_CLGD5430   1450  /* CL-GD5430        */
#define SVGACHIP_CLGD5432   1451  /* CL-GD5432        */
#define SVGACHIP_CLGD5434   1452  /* CL-GD5434        */
#define SVGACHIP_CLGD5436   1453  /* CL-GD5436        */
#define SVGACHIP_CLGD7541   1460  /* CL-GD7541        */
#define SVGACHIP_CLGD7542   1461  /* CL-GD7542        */
#define SVGACHIP_CLGD7543   1462  /* CL-GD7543        */
#define SVGACHIP_CLGD7548   1463  /* CL-GD7548        */

#define SVGACHIP_ET3000     1500  /* ET3000AX/BX/BP */
#define SVGACHIP_ET4000AX   1510  /* ET4000AX       */
#define SVGACHIP_ET4000W32  1520  /* ET4000/W32     */
#define SVGACHIP_ET4000W32i 1521  /* ET4000/W32i    */
#define SVGACHIP_ET4000W32p 1522  /* ET4000/W32p    */

#define SVGACHIP_KS82C605 1600  /* KS82C605 */

#define SVGACHIP_M3121 1700  /* M3121 */

#define SVGACHIP_OTI037C 1800  /* OTI-037C */
#define SVGACHIP_OTI057  1801  /* OTI-057  */
#define SVGACHIP_OTI067  1802  /* OTI-067  */
#define SVGACHIP_OTI077  1803  /* OTI-077  */
#define SVGACHIP_OTI083  1810  /* OTI-083  */
#define SVGACHIP_OTI087  1811  /* OTI-087  */

#define SVGACHIP_RTG3103 1900  /* RTG3103          */
#define SVGACHIP_RTG3105 1901  /* RTG31030/RTG3105 */
#define SVGACHIP_RTG3106 1902  /* RTG3106          */

#define SVGACHIP_TVGA8800BR  2000  /* TVGA8800BR            */
#define SVGACHIP_TVGA8800CS  2010  /* TVGA8800CS            */
#define SVGACHIP_TVGA8900B   2020  /* TVGA8900B             */
#define SVGACHIP_TVGA8900C   2021  /* TVGA8900C             */
#define SVGACHIP_TVGA9000    2022  /* TVGA9000              */
#define SVGACHIP_TVGA8900CL  2023  /* TVGA8900CL(TVGA8900D) */
#define SVGACHIP_TVGA9000i   2024  /* TVGA9000i             */
#define SVGACHIP_TVGA8900CXr 2025  /* TVGA8900CXr           */
#define SVGACHIP_TLCD9100B   2030  /* TLCD9100B             */
#define SVGACHIP_TGUI9420    2031  /* TGUI9420              */
#define SVGACHIP_TVGALX8200  2032  /* TVGALX8200            */
#define SVGACHIP_TGUI9400CXi 2033  /* TGUI9400CXi           */
#define SVGACHIP_TLCD9320    2034  /* TLCD9320              */

#define SVGACHIP_PVGA1A   2100  /* PVGA1A          */
#define SVGACHIP_WD90C00  2101  /* WD90C00(PVGA1B) */
#define SVGACHIP_WD90C10  2110  /* WD90C10(PVGA1M) */
#define SVGACHIP_WD90C11  2111  /* WD90C11(PVGA1C) */
#define SVGACHIP_WD90C20  2120  /* WD90C20(PVGA1F) */
#define SVGACHIP_WD90C20A 2121  /* WD90C20A        */
#define SVGACHIP_WD90C22  2122  /* WD90C22(PVGA1F) */
#define SVGACHIP_WD90C24  2123  /* WD90C24         */
#define SVGACHIP_WD90C26A 2124  /* WD90C26A        */
#define SVGACHIP_WD90C30  2130  /* WD90C30(PVGA1D) */
#define SVGACHIP_WD90C31  2131  /* WD90C31         */
#define SVGACHIP_WD90C33  2132  /* WD90C33         */
#define SVGACHIP_WD90C35  2133  /* WD90C35         */

#define SVGACHIP_USER 9000  /* User chip */

/* BPP(Bits per pixel) index */

#define BPP4  0
#define BPP8  1
#define BPP15 2
#define BPP16 3
#define BPP24 4
#define BPP32 5

/* Resolution index */

#define RESNONE (-1)
#define RES640  0
#define RES800  1
#define RES1024 2
#define RES1280 3
#define RES1600 4


/** Type definition ********************************************************/

/* Information on Super VGA */

#ifndef SVGAINFO_T
    #define SVGAINFO_T
    typedef struct _svgainfo_t {
        int ID;          /* ID of Super VGA chip family     */
        int chipID;      /* ID of Super VGA chip revision   */
        size_t memsize;  /* On-board memory size in K bytes */
        bool rwbank;     /* R/W Dual Bank support           */
        bool (far *detectsvga)(void);
        word (far *getmodenum)(int hanmode);
        bool (far *checkmemsize)(int hanmode);
        int  (far *setmode)(int hanmode);
        word (far *setbank)(void);
        word (far *setrbank)(void);
        word (far *setwbank)(void);
        void (far *resetmode)(void);
        struct _svgainfo_t far *nextinfo;
    } svgainfo_t;
#endif


/** Functions declarations *************************************************/

#ifdef __cplusplus
extern "C" {
#endif

void far svga_addlist(svgainfo_t far *svgainfo);

svgainfo_t far *far _detectsvga(void);  /* Autodetect Super VGAs */

/* SVGA subroutines */

word far svga_findbios(void);
byte far svga_readindex(word port, byte index, byte mask);
void far svga_writeindex(word port, byte index, byte value, byte mask);
void far svga_setindex(word port, byte index, byte value);
void far svga_clearindex(word port, byte index, byte value);
bool far svga_testindex(word port, byte index, byte mask);
byte far svga_readport(word port, byte mask);
bool far svga_testport(word port, byte mask);

word far svga_getCAR(void);

void far svga_getbppres(int hanmode, int far *bpp, int far *res);
bool far svga_checkmemsize(int hanmode, int memsize);
bool far svga_setmode(byte modenum);
void far svga_setmemmap(int size);

void far svga_setdacmode(byte andmask, byte ormask);
void far svga_setdac2comm(void);
void far svga_setdac2pel(void);

int far farmemcmp(const void far *s1, const void far *s2, size_t n);

#ifdef __cplusplus
}
#endif


/** External variables *****************************************************/

/* SVGA information of Super VGA chips */

extern svgainfo_t _svgainfo_VESA;
extern svgainfo_t _svgainfo_ARK;
extern svgainfo_t _svgainfo_ATI18800;
extern svgainfo_t _svgainfo_ATI28800;
extern svgainfo_t _svgainfo_ATI68800;
extern svgainfo_t _svgainfo_AVGA;
extern svgainfo_t _svgainfo_CLGD5X0;
extern svgainfo_t _svgainfo_CLGD54XX;
extern svgainfo_t _svgainfo_CLGD64XX;
extern svgainfo_t _svgainfo_ET3000;
extern svgainfo_t _svgainfo_ET4000AX;
extern svgainfo_t _svgainfo_ET4000W32;
extern svgainfo_t _svgainfo_KS82C605;
extern svgainfo_t _svgainfo_M3121;
extern svgainfo_t _svgainfo_OTI08X;
extern svgainfo_t _svgainfo_OTI0X7;
extern svgainfo_t _svgainfo_RTG310X;
extern svgainfo_t _svgainfo_TVGA8800BR;
extern svgainfo_t _svgainfo_TVGA8800CS;
extern svgainfo_t _svgainfo_TVGA8900;
extern svgainfo_t _svgainfo_WD90C00;
extern svgainfo_t _svgainfo_WD90CXX;
extern svgainfo_t _svgainfo_USER;

/* The head of the linked list of SVGA informations */

extern svgainfo_t far *_svgainfolist;

/* Detected SVGA information */

extern svgainfo_t far *_cursvgainfo;

/* Detected BIOS */

extern bool _CIRRUS_biosdetected;
extern bool _CLGD54XX_biosdetected;
extern bool _CLGD64XX_biosdetected;
extern bool _EAGLE2_biosdetected;
extern bool _EVEREX_biosdetected;
extern bool _GENOA_biosdetected;
extern bool _RTVGA_biosdetected;
extern bool _RTVGA_detectbios;
extern bool _WD_biosdetected;

/* The starting segment address of the active display segment */

extern word _dispseg;

/* The starting segment address of the VGA BIOS */

extern word _biosseg;

/* The current bank */

extern byte _bank, _rbank, _wbank;

/* If true, R/W dual bank supported */

extern bool _rwbank;

/* If true, detect VESA only */
/* The default is false      */

extern bool _detectVESAonly;

#endif
