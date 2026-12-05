/*
 *      File DEVLINK.C
 *      Device switches, selectors, linkers and link tables
 *
 *      The library calls the device drivers through "switches" (pointers
 *      such as _hputfont16x16).  A "linker" (LINK_xxx) enters the driver
 *      of one device in a connector table, a "selector" (SELECT_xxx)
 *      copies the connector of the current device to the switch.  In the
 *      original this let the DOS linker leave out the drivers a program
 *      did not ask for (HANDEV\SELECT\*.ASM, HANLINK\*).
 *
 *      The DJGPP port keeps the whole interface.  The devices without a
 *      driver here (CGA, HGC, X Mode) have empty linkers, so selecting
 *      one of them ends in the "Device not linked!" error as it did when
 *      a program forgot to link a device.
 */


#include "handev.h"
#include "hanlink.h"
#include "hanmode.h"
#include "hanout.h"
#include "hanselct.h"
#include "hansvga.h"
#include "hansw.h"

#define MAXDEVMODE 10

void far puterr(const char far *message, int status);


/** Errors *****************************************************************/

static void PutSelectError(void)
{
    puterr("\r\nFatal error: Switch not selected!\r\n", 1);
}

static void PutLinkError(void)
{
    puterr("\r\nFatal error: Device not linked!\r\n", 1);
}


/** Switches, connector tables and selectors *******************************/

#define DEVFUNCS(X)                                                           \
    X(hbackscroll,      void, (int, int, int, int, int))                      \
    X(hclrscr,          void, (int, int, int, int, int))                      \
    X(hgetimage,        void, (int, int, int, int, void *))                   \
    X(hgetpixel,        int,  (int, int))                                     \
    X(hhline,           void, (int, int, int, int))                           \
    X(hloadregs,        void, (void))                                         \
    X(hputfont8x16,     void, (int, int, void *, int, int))                   \
    X(hputfont16x16,    void, (int, int, void *, int, int))                   \
    X(hputfont12x24,    void, (int, int, void *, int, int))                   \
    X(hputfont24x24,    void, (int, int, void *, int, int))                   \
    X(hputfont8nx16m,   void, (int, int, void *, int, int, int, int))         \
    X(hputfont16nx16m,  void, (int, int, void *, int, int, int, int))         \
    X(hputimage,        void, (int, int, int, int, void *))                   \
    X(hputORfont8x16,   void, (int, int, void *, int))                        \
    X(hputORfont16x16,  void, (int, int, void *, int))                        \
    X(hputORfont12x24,  void, (int, int, void *, int))                        \
    X(hputORfont24x24,  void, (int, int, void *, int))                        \
    X(hputORfont8nx16m, void, (int, int, void *, int, int, int, int))         \
    X(hputORfont16nx16m, void, (int, int, void *, int, int, int, int))        \
    X(hputpixel,        void, (int, int, int))                                \
    X(hputsprite,       void, (int, int, int, int, void *, void *))           \
    X(hsaveregs,        void, (void))                                         \
    X(hscroll,          void, (int, int, int, int, int))                      \
    X(hvline,           void, (int, int, int, int))

#define DEFINE_SWITCH(name, ret, args)                                        \
    ret (*_##name) args = (ret (*) args)PutSelectError;                       \
    static ret (*CN_##name[MAXDEVMODE]) args;                                 \
    void SELECT_##name(int mode)                                              \
    {                                                                         \
        if (mode < 0 || mode >= MAXDEVMODE) return;                           \
        _##name = (CN_##name[mode] != NULL)                                   \
                  ? CN_##name[mode] : (ret (*) args)PutLinkError;             \
    }

DEVFUNCS(DEFINE_SWITCH)

void SELECT_all(int mode)
{
#define SELECT_ONE(name, ret, args) SELECT_##name(mode);
    DEVFUNCS(SELECT_ONE)
}

/* Bank switching is done by the display memory module of this port */

void SELECT_hsetbank(word (*setbank)(void), word (*setrbank)(void),
                     word (*setwbank)(void))
{
    (void)setbank, (void)setrbank, (void)setwbank;
}

void selecthan(selectorptr_t *selecttable, int mode)
{
    while (*selecttable != NULL) (*selecttable++)(mode);
}

static signed char _selectmode[MAXHANMODE + 1] = {
  /*  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, */
     -1,  1,  2,  2,  3,  2,  0, -1, -1, -1,
  /* 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, */
      5,  5,  2,  5,  4,  5,  4,  5,  4,  5,
  /* 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, */
      6,  6,  6,  6,  6,  6,  6,  6,  6,  6,
  /* 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, */
      7,  8,  7,  8,  7,  8,  7,  8,  7,  8,
  /* 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, */
      9,  9,  9,  9,  9,  9,  9,  9,  9,  9,
};

int _autoselect(int hanmode)
{
    if (hanmode <= 0 || hanmode >= MAXHANMODE) return ERROR;
    return _selectmode[hanmode];
}

selectorptr_t _all_select[] = {
    SELECT_all,
    NULL
};

selectorptr_t _textemul_select[] = {
    SELECT_hclrscr,
    SELECT_hputfont16x16,
    SELECT_hputfont8x16,
    SELECT_hscroll,
    NULL
};


/** Device linkers *********************************************************/

#define LINK_ONE(name, ret, args)                                             \
    void LINK_DEV(name)(void) { CN_##name[DEVMODE] = DEV(name); }
#define LINK_NONE(name, ret, args)                                            \
    void LINK_DEV(name)(void) {}
#define CALL_LINK(name, ret, args) LINK_DEV(name)();

#define DEVMODE EGAMODE
#define DEV(name) EGA_##name
#define LINK_DEV(name) LINK_EGA_##name
DEVFUNCS(LINK_ONE)
void LINK_EGA_all(void) { DEVFUNCS(CALL_LINK) }
#undef DEVMODE
#undef DEV
#undef LINK_DEV

#define DEVMODE V32MODE
#define DEV(name) V32_##name
#define LINK_DEV(name) LINK_V32_##name
DEVFUNCS(LINK_ONE)
void LINK_V32_all(void) { DEVFUNCS(CALL_LINK) }
#undef DEVMODE
#undef DEV
#undef LINK_DEV

#define DEVMODE E1KMODE
#define DEV(name) E1K_##name
#define LINK_DEV(name) LINK_E1K_##name
DEVFUNCS(LINK_ONE)
void LINK_E1K_all(void) { DEVFUNCS(CALL_LINK) }
#undef DEVMODE
#undef DEV
#undef LINK_DEV

#define DEVMODE VGAMODE
#define DEV(name) VGA_##name
#define LINK_DEV(name) LINK_VGA_##name
DEVFUNCS(LINK_ONE)
void LINK_VGA_all(void) { DEVFUNCS(CALL_LINK) }
#undef DEVMODE
#undef DEV
#undef LINK_DEV

#define DEVMODE HICMODE
#define DEV(name) HIC_##name
#define LINK_DEV(name) LINK_HIC_##name
DEVFUNCS(LINK_ONE)
void LINK_HIC_all(void) { DEVFUNCS(CALL_LINK) }
#undef DEVMODE
#undef DEV
#undef LINK_DEV

#define DEVMODE TRCMODE
#define DEV(name) TRC_##name
#define LINK_DEV(name) LINK_TRC_##name
DEVFUNCS(LINK_ONE)
void LINK_TRC_all(void) { DEVFUNCS(CALL_LINK) }
#undef DEVMODE
#undef DEV
#undef LINK_DEV

#define DEVMODE XTRMODE
#define DEV(name) XTR_##name
#define LINK_DEV(name) LINK_XTR_##name
DEVFUNCS(LINK_ONE)
void LINK_XTR_all(void) { DEVFUNCS(CALL_LINK) }
#undef DEVMODE
#undef DEV
#undef LINK_DEV

/* Devices that are not part of this port */

#define LINK_DEV(name) LINK_CGA_##name
DEVFUNCS(LINK_NONE)
void LINK_CGA_all(void) {}
#undef LINK_DEV

#define LINK_DEV(name) LINK_HGC_##name
DEVFUNCS(LINK_NONE)
void LINK_HGC_all(void) {}
#undef LINK_DEV

#define LINK_DEV(name) LINK_XMD_##name
DEVFUNCS(LINK_NONE)
void LINK_XMD_all(void) {}
#undef LINK_DEV

/* The only Super VGA interface of this port is VESA, which is always */
/* present in the list of the SVGA informations.                      */

void LINK_SVGA_all(void)     {}
void LINK_HICOL_all(void)    {}
void LINK_TRUECOL_all(void)  {}
void LINK_XTRUECOL_all(void) {}

void linkhan(linkerptr_t *linktable)
{
    while (*linktable != NULL) (*linktable++)();
}


/** Pre-defined link tables ************************************************/

#define ALL_TABLE(table, dev, svga)                                           \
    linkerptr_t table[] = { LINK_##dev##_all, svga, NULL };

#define TEXTEMUL_TABLE(table, dev, svga)                                      \
    linkerptr_t table[] = {                                                   \
        LINK_##dev##_hclrscr, LINK_##dev##_hputfont16x16,                     \
        LINK_##dev##_hputfont8x16, LINK_##dev##_hscroll, svga, NULL           \
    };

ALL_TABLE(_stdhan_HGCEGA_all_link, EGA, NULL)
ALL_TABLE(_stdhan_CGA_all_link, CGA, NULL)
ALL_TABLE(_stdhan_HGC_all_link, HGC, NULL)
ALL_TABLE(_stdhan_EGA_all_link, EGA, NULL)
ALL_TABLE(_stdhan_V32_all_link, V32, NULL)
ALL_TABLE(_hiresstdhan_EGA_all_link, EGA, LINK_SVGA_all)
ALL_TABLE(_hiresstdhan_E1K_all_link, E1K, LINK_SVGA_all)
ALL_TABLE(_hiresstdhan_VGA_all_link, VGA, LINK_SVGA_all)
ALL_TABLE(_hicolstdhan_HIC_all_link, HIC, LINK_HICOL_all)
ALL_TABLE(_truestdhan_TRC_all_link, TRC, LINK_TRUECOL_all)
ALL_TABLE(_truestdhan_XTR_all_link, XTR, LINK_XTRUECOL_all)
ALL_TABLE(_xhan_XMD_all_link, XMD, NULL)

TEXTEMUL_TABLE(_stdhan_HGCEGA_textemul_link, EGA, NULL)
TEXTEMUL_TABLE(_stdhan_CGA_textemul_link, CGA, NULL)
TEXTEMUL_TABLE(_stdhan_HGC_textemul_link, HGC, NULL)
TEXTEMUL_TABLE(_stdhan_EGA_textemul_link, EGA, NULL)
TEXTEMUL_TABLE(_stdhan_V32_textemul_link, V32, NULL)
TEXTEMUL_TABLE(_hiresstdhan_EGA_textemul_link, EGA, LINK_SVGA_all)
TEXTEMUL_TABLE(_hiresstdhan_E1K_textemul_link, E1K, LINK_SVGA_all)
TEXTEMUL_TABLE(_hiresstdhan_VGA_textemul_link, VGA, LINK_SVGA_all)
TEXTEMUL_TABLE(_hicolstdhan_HIC_textemul_link, HIC, LINK_HICOL_all)
TEXTEMUL_TABLE(_truestdhan_TRC_textemul_link, TRC, LINK_TRUECOL_all)
TEXTEMUL_TABLE(_truestdhan_XTR_textemul_link, XTR, LINK_XTRUECOL_all)
TEXTEMUL_TABLE(_xhan_XMD_textemul_link, XMD, NULL)
