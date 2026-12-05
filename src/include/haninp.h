/*
 *      File HANINP.H
 *      A Header for Hangul Input Library
 *      '95.8.20,25-28,31, 9.1-3,9-10,24
 *      '96.1.5-6, 2.8, 3.18-21,30-31, 4.23,25
 *      Written by Inkeon Lim
 */


#ifndef _HANINP_H_
#define _HANINP_H_

#ifndef __TIME_T
    #include <time.h>
#endif

#ifndef _HANGET_H_
    #include "hanget.h"
#endif


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Single character input */

input_t *inp_open(void);
void inp_init(input_t *input);
void inp_close(input_t *input);

void inp_getxch_c(input_t *input, const xkey_t *xkey);

void inp_getch_c(input_t *input, const xkey_t *xkey);

/* Line input */

line_t *line_getln(byte *string, size_t n);
int line_getln_c(line_t **linep, const xkey_t *xkey);

line_t *line_getline(byte *string, size_t n);
int line_getline_c(line_t **linep, const xkey_t *xkey);

line_t *line_getlongline(byte *string, size_t maxlen, size_t fieldlen);
int line_getlongline_c(line_t **linep, const xkey_t *xkey);

line_t *line_getdata(byte *string, const byte *picture);
int line_getdata_c(line_t **linep, const xkey_t *xkey);

line_t *line_getnumdata(char *string, const char *picture);
int line_getnumdata_c(line_t **linep, const xkey_t *xkey);

line_t *line_tinypad(tpadinfo_t *tpadinfo);
int line_tinypad_c(line_t **linep, const xkey_t *xkey);

/* Direct line manipulation to support mouse */

bool line_isinfield(line_t *line, int px, int py);
int line_calcurp(line_t *line, int px);
void line_setpxy0(line_t *line, int px0, int py0);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

/* Cursor manipulation */

#define csr_reset(input) ((input)->isnotfirst = false)
#define csr_restart(input) ((input)->restart = true)
#define csr_setbuf(input, cursorbuf) ((input)->cursor = (cursorbuf))

/* Key input manipulation for single character input */

#define inp_isinput(input) \
        ((bool)((input)->xkey.key != NUL || (input)->kind != ASCII))
#define inp_iscombi(input) \
        ((bool)((input)->lastkind == HANCOMBI1ST || \
        (input)->lastkind == HANCOMBI))

#define inp_getkey(input) ((input)->xkey.key)
#define inp_getkind(input) ((input)->kind)
#define inp_getlastkey(input) ((input)->lastxkey.key)
#define inp_getlastkind(input) ((input)->lastkind)

#define inp_setkey(input, _key) \
        (xkey_set(&(input)->xkey, (_key)), (input)->kind = ASCII)
#define inp_setkeykind(input, _key, _kind) \
        (xkey_set(&(input)->xkey, (_key)), (input)->kind = (_kind))
#define inp_setxkey(input, _xkey) ((input)->xkey = *(_xkey))

/* Key input manipulation for line input */

#define line_iscombi(line) inp_iscombi(&(line)->input)
#define line_isend(line) ((bool)((line) == NULL))

#define line_isinput(line) \
        ((bool)((line)->input.xkey.key != NUL || (line)->input.kind != ASCII))
#define line_isendkey(line)                             \
        ((bool)((line)->input.xkey.key == _key.enter || \
        (line)->input.xkey.key == _key.cancel))

#define line_getkey(line) ((line)->input.xkey.key)
#define line_getkind(line) ((line)->input.kind)
#define line_setkey(line, _key) \
        (xkey_set(&(line)->input.xkey, (_key)), (line)->input.kind = ASCII)
#define line_setkeykind(line, _key, _kind) \
        (xkey_set(&(line)->input.xkey, (_key)), (line)->input.kind = (_kind))

/* Direct line manipulation */

#define line_getstr(line, fixcombi) ((line)->getstr(line, fixcombi))
#define line_setstr(line, str) ((line)->setstr(line, str))
#define line_putstr(line, putall) ((line)->putstr(line, putall))
#define line_strhins(line) ((line)->hins(line))
#define line_streins(line) ((line)->eins(line))
#define line_strhdel(line) ((line)->hdel(line))

#define line_getpx0(line) ((line)->px0)
#define line_getpy0(line) ((line)->py0)

#define line_getcurp(line) ((line)->curp)
#define line_getlastp(line) ((line)->lastp)
#define line_setcurp(line, curp, lastp) ((line)->setcurp(line, curp, lastp))

#define line_getmax(line) ((line)->max)

#define line_getinfo(line, info) ((line)->getinfo(info))
#define line_setinfo(line, info) ((line)->getinfo(info))


/** External variables *****************************************************/

/* Cursor control */

extern void (*csr_show)(input_t *input, int c);
extern void (*csr_remove)(input_t *input);

#endif
