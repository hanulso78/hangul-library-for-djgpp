/*
 *      File HANGET.H
 *      A Header for Input Functions
 *      '95.8.20,25-28,31, 9.1-2
 *      '96.1.5-6,18, 2.8, 3.18-21,31, 4.6
 *      Written by Inkeon Lim
 */


#ifndef _HANGET_H_
#define _HANGET_H_

#ifndef __TIME_T
    #include <time.h>
#endif

#ifndef _HANTYPES_H_
    #include "hantypes.h"
#endif


/** Macro constants ********************************************************/

#define MAXKEYBUF 8

#ifndef NUL
    #define NUL '\x00'
#endif

#define DUMMYXKEY (&_dummyxkey)

#define DUMMYKEY 0xff00


/** Macro constants ********************************************************/

/* Macro constants for iswhat */

#define IS_CTRL    0x01
#define IS_KOREAN  0x02
#define IS_ALPHA   0x04
#define IS_DIGIT   0x08
#define IS_SPECIAL 0x10
#define IS_SIGN    0x20
#define IS_SPACE   0x40
#define IS_USER    0x80


/** Type definitions *******************************************************/

#ifndef XKEY_T
    #define XKEY_T
    typedef struct {
        int key;
        int scan;
        word status;
    } xkey_t;
#endif

enum shiftstatus_t {
    NO_SHIFT     = 0x0000,
    RIGHT_SHIFT  = 0x0001,
    LEFT_SHIFT   = 0x0002,
    SHIFT        = 0x0003,
    CTRL         = 0x0004,
    ALT          = 0x0008,
    SCROLL_LOCK  = 0x0010,
    NUM_LOCK     = 0x0020,
    CAPS_LOCK    = 0x0040,
    INSERT       = 0x0080,
    LEFT_CTRL    = 0x0100,
    LEFT_ALT     = 0x0200,
    RIGHT_CTRL   = 0x0400,
    RIGHT_ALT    = 0x0800,
    RESERVED1    = 0x1000,
    RESERVED2    = 0x2000,
    EXT_KEY      = 0x4000,  /* These 2 bits are used not for shiftstatus, */
    RAW_KEY      = 0x8000,  /* but for the status member of xkey_t        */
    SHIFTSTATUS  = 0xffff,  /* Let shiftstatus function return all bits   */
};

enum charkind_t {
    ASCII, HANGUL1ST, HANGUL2ND, HANCOMBI1ST, HANCOMBI, HANNULL
};

/* Key input buffer */

typedef struct {
    xkey_t xkey;
    enum charkind_t kind;
} kbuf_t;

/* Input information                                             */
/* Note: DO NOT refer this members directly!                     */
/*       The structure may be changed anytime without any notice */

typedef struct {
    xkey_t xkey;  /* For key input */
    enum charkind_t kind;
    xkey_t lastxkey;
    enum charkind_t lastkind;

    han_t han;      /* For Hangul combination */
    byte hstr[3];
    byte hanja[3];  /* For Hanja combination */
    int curidx, curchar;
    bool ishanjabox;

    kbuf_t kbuf[MAXKEYBUF];  /* Key buffer */
    int keyfirst, keylast;

    bool isnotfirst;  /* For cursor display */
    bool isreversed;
    bool iscombi;
    clock_t clock0;
    bool restart;

    const byte *cursor;  /* For CM_BUFFERED */

    int lastapx, lastapy;  /* For CM_DIRECTUNDER */

    long ext[4];  /* For extension */
} input_t;

/* Line information                                               */
/* Note: DO NOT refer this members directly!                      */
/*       The structure may be changed anytime without any notice  */

typedef struct _line_t {
    byte *str;
    int px0, py0;
    int curp;
    int lastp;
    size_t max;

    int lastlen;
    int lasthaninc;
    long linext;

    void (*hins)(struct _line_t *line);
    void (*eins)(struct _line_t *line);
    void (*hdel)(struct _line_t *line);

    bool isfirst;
    input_t input;

    void *saveinfo;     /* To store environment           */
    void *lineinfo;     /* Internal use for line__getline */
    void *addinfo;      /* Additional information         */
    void far *extinfo;  /* For future extension           */

    byte *(*getstr)(struct _line_t *line, bool fixcombi);
    void (*setstr)(struct _line_t *line, byte *str);
    void (*putstr)(struct _line_t *line, bool putall);
    void (*setcurp)(struct _line_t *line, int curp, int lastp);
    void (*getinfo)(struct _line_t *line, void *info);
    void (*setinfo)(struct _line_t *line, void *info);
    void (*extfunc1)(void);
    void (*extfunc2)(void);
} line_t;

/* Tinypad information */

typedef struct {
    byte *buffer;
    bool refresh;
    int x1, y1;
    int width, height;
    int curx, cury;
} tpadinfo_t;


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Low level character input */

int _bioskey(int cmd);

int getxch(void);
int getkey(void);
int ungetxch(int c);

bool keypressed(void);
bool shiftstatus(int shiftkey);
int iswhat(int keycode, const char *user);

int getchext(void);     /* For backward compatibility */
int ungetchext(int c);

/* Low level extended character input */

void getxkey(xkey_t *xkey);
int ungetxkey(xkey_t *xkey);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

#define xkey_isinput(xkey) ((bool)((xkey)->key != NUL))
#define xkey_get(xkey) ((xkey)->key)
#define xkey_getscan(xkey) ((xkey)->scan)
#define xkey_getstatus(xkey) ((xkey)->status)

#define xkey_reset(xkey) ((xkey)->key = (xkey)->scan = (xkey)->status = 0)
#define xkey_set(xkey, _key) \
        ((xkey)->key = (_key), (xkey)->scan = (xkey)->status = 0)


/** External variables *****************************************************/

/* Last key input */

extern int _lastkey;
extern xkey_t _lastxkey;

/* A hook vector */

extern void (*_hookgetxkey)(xkey_t *xkey);

extern xkey_t _dummyxkey;

#endif
