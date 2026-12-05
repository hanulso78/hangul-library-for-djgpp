/*
 *      File HANMODE.H
 *      A Header for Initializing Hangul Modes
 *      '92.2.5
 *      '93.7.25
 *      '94.8.7, 10.5, 11.13
 *      '95.3.18
 *      '96.1.5,24,26
 *      Written by Inkeon Lim
 */


#ifndef _HANMODE_H_
#define _HANMODE_H_

#ifndef _TYPEDEFS_H_
    #include "typedefs.h"
#endif


/** Macro constants ********************************************************/

/* Initialization modes */

#define FIXRESMODE     initfixreshan    /* Fixed Resolution Mode    */
#define STDMODE        initstdhan       /* Normal Standard Mode     */
#define BGIMODE        initbgihan       /* Normal BGI Mode          */
#define HIRESSTDMODE   inithiresstdhan  /* Hi-Res Standard Mode     */
#define HIRESBGIMODE   inithiresbgihan  /* Hi-Res BGI Mode          */
#define HICOLSTDMODE   inithicolstdhan  /* Hi-Color Standard Mode   */
#define HICOLBGIMODE   inithicolbgihan  /* Hi-Color BGI Mode        */
#define TRUESTDMODE    inittruestdhan   /* True-Color Standard Mode */
#define TRUEBGIMODE    inittruebgihan   /* True-Color BGI Mode      */
#define XMODE          initxhan         /* X Mode                   */

/*
 * Normal graphics modes
 *
 * HGC: Hercules Graphics Card(Adapter)
 * EGA: Enhanced Graphics Adapter
 * VGA: Video Graphics Array
 * CGA: Color Graphics Adapter
 */

#define HANDETECT     0  /* Autodetection             */
#define HANHGC        1  /* HGC           640x400x2   */
#define HANEGA        2  /* EGA           640x350x16  */
#define HANVGA        3  /* Standard VGA  640x480x16  */
#define HANVGA320HI   4  /* Standard VGA  320x200x256 */
#define HANVGA640X400 5  /* Standard VGA  640x400x16  */
#define HANCGA        6  /* CGA           640x200x2   */

/* SVGA modes (SVGA: Super VGA) */

#define HANSVGA640X400HI 10  /* Super VGA 640x400x256   */
#define HANSVGA640HI     11  /* Super VGA 640x480x256   */
#define HANSVGA800LO     12  /* Super VGA 800x600x16    */
#define HANSVGA800HI     13  /* Super VGA 800x600x256   */
#define HANSVGA1024LO    14  /* Super VGA 1024x768x16   */
#define HANSVGA1024HI    15  /* Super VGA 1024x768x256  */
#define HANSVGA1280LO    16  /* Super VGA 1280x1024x16  */
#define HANSVGA1280HI    17  /* Super VGA 1280x1024x256 */

/* Hi-Color SVGA modes */

#define HANHICOL640LO  20  /* Hi-Color Super VGA 640x480x32K   */
#define HANHICOL640HI  21  /* Hi-Color Super VGA 640x480x64K   */
#define HANHICOL800LO  22  /* Hi-Color Super VGA 800x600x32K   */
#define HANHICOL800HI  23  /* Hi-Color Super VGA 800x600x64K   */
#define HANHICOL1024LO 24  /* Hi-Color Super VGA 1024x768x32K  */
#define HANHICOL1024HI 25  /* Hi-Color Super VGA 1024x768x64K  */
#define HANHICOL1280LO 26  /* Hi-Color Super VGA 1280x1024x32K */
#define HANHICOL1280HI 27  /* Hi-Color Super VGA 1280x1024x64K */

/* True-Color SVGA modes */

#define HANTRUE640LO  30  /* True-Color Super VGA 640x480x16M   */
#define HANTRUE640HI  31  /* True-Color Super VGA 640x480x32M   */
#define HANTRUE800LO  32  /* True-Color Super VGA 800x600x16M   */
#define HANTRUE800HI  33  /* True-Color Super VGA 800x600x32M   */
#define HANTRUE1024LO 34  /* True-Color Super VGA 1024x768x16M  */
#define HANTRUE1024HI 35  /* True-Color Super VGA 1024x768x32M  */
#define HANTRUE1280LO 36  /* True-Color Super VGA 1280x1024x16M */
#define HANTRUE1280HI 37  /* True-Color Super VGA 1280x1024x32M */

/* X Modes */

#define HANXMODE320X200 40  /* X Mode 320x200x256, 4 Pages      */
#define HANXMODE320X240 41  /* X Mode 320x240x256, 3 Pages, 1:1 */
#define HANXMODE320X400 42  /* X Mode 320x400x256, 2 Pages      */
#define HANXMODE360X200 43  /* X Mode 360x200x256, 4 Pages      */
#define HANXMODE360X240 44  /* X Mode 360x240x256, 3 Pages      */
#define HANXMODE360X400 45  /* X Mode 360x400x256, 2 Pages      */
#define HANXMODE376X282 46  /* X Mode 376x282x256, 2 Pages, 1:1 */
#define HANXMODE376X308 47  /* X Mode 376x282x256, 2 Pages      */

/* Limits */

#define MAXHANMODE   50  /*  0 - 49 */
#define MAXSVGAMODE  30  /* 10 - 39 */
#define MAXHIRESMODE 10  /* 10 - 19 */
#define MAXHICOLMODE 10  /* 20 - 29 */
#define MAXTRUEMODE  10  /* 30 - 39 */
#define MAXXMODE     10  /* 40 - 49 */


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize the Hangul Library and the graphics mode */

int initfixreshan(int hanmode);    /* For Fixed Resolution Mode    */
int initstdhan(int hanmode);       /* For Normal Standard Mode     */
int initbgihan(int hanmode);       /* For Normal BGI Mode          */
int inithiresstdhan(int hanmode);  /* For Hi-Res Standard Mode     */
int inithiresbgihan(int hanmode);  /* For Hi-Res BGI Mode          */
int inithicolstdhan(int hanmode);  /* For Hi-Color Standard Mode   */
int inithicolbgihan(int hanmode);  /* For Hi-Color BGI Mode        */
int inittruestdhan(int hanmode);   /* For True-Color Standard Mode */
int inittruebgihan(int hanmode);   /* For True-Color BGI Mode      */
int initxhan(int hanmode);         /* For X Mode                   */

/* Close the Hangul Library and the graphics mode */

void closehan(void);

#ifdef __cplusplus
}
#endif


/** External variables *****************************************************/

/* The current Hangul mode of the Hangul System */

extern /*const*/ int _hanmode;

/* Allow mode setting when initialize the Hangul System or exit the program */
/* If false,                                                                */
/* user must call the hsetgraphmode function or the BIOS interrupt          */
/* during the initialization procedure,                                     */
/* and must call hrestorecrtmode or the BIOS interrupt                      */
/* before exit the program                                                  */
/* This option is effective                                                 */
/* ONLY in Standard Modes NOT in BGI Modes                                  */
/* The default is true                                                      */

extern bool _allowmodesetting;

/* The active display page of HGC or EGA */
/* The value is either 0 or 1            */
/* Must be set before initialization     */
/* The default is 0                      */

extern int _page;

/* Indicate whether in Standard Modes or in BGI Modes */

extern /*const*/ bool _isstdmode;

/* If true, in graphics mode                          */
/* else in text mode(the alphanumeric mode)           */
/* Set by hrestorecrtmode and hsetgraphmode functions */

extern /*const*/ bool _isgraphmode;

#endif
