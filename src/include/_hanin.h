/*
 *      File _HANIN.H
 *      A Kernel for Hangul Input Library
 *      '90.8.29, 9.4
 *      '91.3.25-28, 4.14, 6.20-21, 8.3-4,15-18
 *      '92.2.5, 4.28, 6.20
 *      '93.3.25, 4.4, 5.25
 *      '94.12.1,6-8,14-16,26,28
 *      '95.4.27-28, 8.20,25-28,31, 9.1-3,5
 *      '96.1.5-6, 4.6
 *      Written by Inkeon Lim
 */


#ifndef _HANIN_KERN_
#define _HANIN_KERN_

#ifndef __TIME_T
    #include <time.h>
#endif

#ifndef isprint
    #include <ctype.h>
#endif

#ifndef _HANGET_H_
    #include "hanget.h"
#endif


/** Macro constants ********************************************************/

#ifndef INITIAL
    #define INITIAL 0
    #define MEDIAL  1
    #define FINAL   2
#endif


/** Type definition ********************************************************/

typedef struct {
    byte *string;  /* Internal use */
    void (*hookputline)(struct _line_t *buf, int pos, bool reprint);

    bool adjustmaxlen;  /* Parameters for hgetlongline */
    int xbias;

    bool cursormoved;  /* Parameters for htinypad */
    bool lineendignoretail;
    bool checkexitkey;
    bool freezeline;
    bool (*hooknoeditkey)(struct _line_t *buf);
    void (*hooklinemerge)(struct _line_t *buf);
    void (*hookbacklinemerge)(struct _line_t *buf);
    bool (*hookleftmove)(struct _line_t *buf);
    bool (*hookrightmove)(struct _line_t *buf);
    bool (*hookbufover)(struct _line_t *buf, byte *overflowbuf);
} lineinfo_t;


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

void csr_buf_show(input_t *input, int c);
void csr_buf_remove(input_t *input);

void csr_direct_show(input_t *input, int c);
void csr_direct_remove(input_t *input);

void han_procconsonant(byte keyindex, han_t *han0, han_t *han1);
void han_procvowel(byte keyindex, han_t *han0, han_t *han1);
void han_procfinal(byte keyindex, han_t *han0, han_t *han1);
void han_procbackspace(han_t *han);
void han_accept(const han_t *han0, const han_t *han1);
bool han_checkillegalfillcode(const han_t *han0, const han_t *han1);

void han_combine(byte *s, int pos, const han_t *han);
bool han_isfixed(const han_t *han);
void han_init(han_t *han);

void inp__getxch_c(input_t *input, const xkey_t *xkey, bool fixmode,
                   bool hangulmode);
void inp__pushkey(input_t *input, const xkey_t *xkey, enum charkind_t kind);

bool line_inshanspace(line_t *line);
bool line_fixeng(line_t *line, byte c);

void lineinfo__reset(lineinfo_t *lineinfo);
int  line__getline(line_t *line, byte *string, size_t n);
void line__getline_c(line_t *line, const xkey_t *xkey);
int  line__initline(line_t *line, byte *string, int px0, int py0, int curp,
		    size_t n);
void line__closeline(line_t *line);
void line__resetline(line_t *line, byte *string);
void line__putline(line_t *line, int pos, bool reprint);
bool line__islinetail(byte *line, int curp, size_t n);
void line___putstr(line_t *line, bool putall);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

#define inp__resetkey(input)                           \
        ((input)->xkey.key = NUL,                      \
        (input)->xkey.scan = (input)->xkey.status = 0, \
        (input)->kind = ASCII)
#define inp__sethan(input, _han) ((input)->han = *(_han))
#define inp__gethan(input) (&(input)->han)

#define line__setcursormoved(line, _cursormoved) \
        (((lineinfo_t *)(line)->lineinfo)->cursormoved = (_cursormoved))
#define line__getcursormoved(line) \
        (((lineinfo_t *)(line)->lineinfo)->cursormoved)

#define _isprint(c) ((c) < 128 && isprint((c)))
#define inp__isprint(input) \
        ((input)->xkey.key < 128 && isprint((input)->xkey.key))
#define line__isprint(line) \
        ((line)->input.xkey.key < 128 && isprint((line)->input.xkey.key))


/** External variables *****************************************************/

extern input_t *_lastinput;

extern const byte *_cursorbuf;  /* For hsetcursorbuf */

/* Used in CM_DIRECTUNDER */

extern byte *_cursorscrbuf;
extern int _cursorwidth, _cursorheight;
extern int _cursorstart, _cursorend;

/* Options for strndel */
/* The default is '\0' */

extern char _tailfillchar;

#endif
