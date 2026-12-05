# Per-file source fixes applied by port.py after the generic rewrites.
# Keys are lower-case paths relative to the src directory; values are lists
# of
#     (old bytes, new bytes)              exact replacement, or
#     ("re", pattern, replacement)        regular expression (DOTALL|MULTILINE)
# Every patch must apply, otherwise port.py stops.
#
# Only ASCII is used here: the sources are Johab encoded and are patched as
# raw bytes.

# Poll the mouse (see hanmou/moui/moui.c) at the start of a function
IDLE = ("re", rb'^\{\r?\n', b'{\r\n    hl_idle();\r\n')

# Checks for the pseudo registers of Turbo C
NOVERCHECK = ("re", rb'#if __TURBOC__[^\n]*\n\s*#error[^\n]*\n#endif', b'')



def _disk_struct(m):
    """A structure that is read from a font file: 16-bit ints, no padding"""
    text = m.group(0).replace(b'    int ', b'    short ')
    return text.replace(b'} ' + m.group(1), b'} __attribute__((packed)) '
                        + m.group(1))


PATCHES.update({

    # --- headers ----------------------------------------------------------

    # The headers of the font segment files
    "include/_hanfont.h": [
        ("re", rb'typedef struct \{[^}]*\} (segheader_t);', _disk_struct),
        ("re", rb'typedef struct \{[^}]*\} (comptbl_t);', _disk_struct),
    ],

    # enum COLORS is defined by <conio.h>, which hlcompat.h includes
    "include/hancolor.h": [
        (b'#ifndef __COLORS', b'#if !defined(__COLORS) && !defined(__DJGPP__)'),
    ],

    # DEFCHARSIZE(CHARSIZE24): the argument is a macro for two arguments,
    # which only expands in time with one more level
    "include/hanout.h": [
        (b'#define DEFCHARSIZE(putfont, putch)',
         b'#define DEFCHARSIZE(...) _DEFCHARSIZE(__VA_ARGS__)\r\n'
         b'#define _DEFCHARSIZE(putfont, putch)'),
    ],

    # inithanlib(): GCC pastes tokens like Borland C++ does
    "include/haninit.h": [
        (b'#if __TCPLUSPLUS__ >= 0x0100',
         b'#if defined(__DJGPP__) || __TCPLUSPLUS__ >= 0x0100'),
    ],

    # No interrupt vectors in the DJGPP port
    "include/moui.h": [
        (b'extern interrupt (*_mouioldvector)();',
         b'extern void (*_mouioldvector)();'),
    ],

    # The state of the mouse is refreshed whenever it is read
    "include/hanmou.h": [
        ("re", rb'^(#define mou_(?!clrevn)\w+\([^)]*\)[^\r\n]*?)'
               rb'\b(_moucurevn|_moucurbtnstat|_moucurapx|_moucurapy)\b',
         rb'\1(hl_idle(), \2)'),
    ],
    "include/hanmeq.h": [
        (b'#define meq_getcurevn() _meqcurevn',
         b'#define meq_getcurevn() (hl_idle(), _meqcurevn)'),
        (b'#define meq_isoverflowed() (_meqoverflowcnt > 0)',
         b'#define meq_isoverflowed() (hl_idle(), _meqoverflowcnt > 0)'),
    ],

    # --- sources ----------------------------------------------------------

    # A cast is not an lvalue in ISO C
    "hanin/getch/hgetdval.c": [(b'&(char *)_endptr', b'(char **)&_endptr')],
    "hanin/getch/hgetlval.c": [(b'&(char *)_endptr', b'(char **)&_endptr')],

    # A static function with the name of an external one of _hanin.h
    "hanin/getch/l_getln.c": [
        ("re", rb'^(static void line__putline\([^;{]*;)',
         b'#define line__putline line__putline_\r\n\\1'),
    ],
    "hanin/getch/l_getlon.c": [
        ("re", rb'^(static void line__putline\([^;{]*;)',
         b'#define line__putline line__putline_\r\n\\1'),
    ],

    # 16-bit fields of the font segment and of the image header
    "hanout/font/ldhg.c": [
        (b'int i, index, nfonts, *nfontsp;',
         b'int i, index, nfonts;\r\n    short *nfontsp;'),
        (b'(int *)comptbl->NFonts', b'(short *)comptbl->NFonts'),
    ],
    "hanout/scr/hgetimg.c": [(b'(int far *)bitmap', b'(short far *)bitmap')],
    "hanout/scr/hputimg.c": [(b'(int far *)bitmap', b'(short far *)bitmap')],

    # Reading through a NULL pointer was harmless in real mode (it read the
    # start of the data segment); under DPMI it is a page fault.
    #   inithanlib(mode, hanmode, NULL, engfont) is legal: no Hangul font
    "hanout/font/reghan.c": [
        (b'if (hanfont->body == NULL) {',
         b'if (hanfont != NULL && hanfont->body == NULL) {'),
    ],
    #   inp__pushkey(input, NUL, kind): the key is irrelevant for that kind
    "hanin/getch/i_getxch.c": [
        (b'input->kbuf[input->keylast].xkey = *xkey;',
         b'if (xkey != NULL) input->kbuf[input->keylast].xkey = *xkey;'),
    ],
    #   the examples did it too
    "examples/ex_tpad.c": [
        (b'switch (*keycodep) {', b'if (keycodep != NULL) switch (*keycodep) {'),
    ],
    "examples/ex_vcord.c": [
        (b'if (i != -1 && !meq_isldragevn(mouevn)) continue;',
         b'if (i != -1 && (mouevn == NULL || !meq_isldragevn(mouevn)))\r\n'
         b'            continue;'),
    ],

    "hanmou/mou/minit.c": [
        (b'atexit((atexit_t)mou_close);',
         b'atexit((void (*)(void))mou_close);'),
    ],

    # The mouse event queue is filled by polling
    "hanmou/meq/mqempty.c": [IDLE],
    "hanmou/meq/mqgetevn.c": [IDLE],
    "hanmou/meq/mqgetnum.c": [IDLE],
    "hanmou/meq/mqfindev.c": [IDLE],
    "hanmou/meq/mqfindnx.c": [IDLE],
    "hanmou/meq/mqpopevn.c": [IDLE],
    "hanmou/meq/mqscanev.c": [IDLE],
    "hanmou/meq/mqskipev.c": [IDLE],
    "hanmou/meq/mqskipto.c": [IDLE],

    # The DAC is loaded through its ports, see hlpal.c
    "hanout/sys/hrstargb.c": [
        NOVERCHECK,
        (b'void hresetallrgbpalette(void)',
         b'void _hsetdacblock(int first, int number,\r\n'
         b'                   const rgbpalette_t palettes[], int shift);\r\n'
         b'\r\nvoid hresetallrgbpalette(void)'),
        ("re", rb'_ES = FP_SEG\(rgb\);.*?geninterrupt\(0x10\);',
         b'_hsetdacblock(0, ncolors, (const rgbpalette_t *)rgb, 0);'),
    ],
})
