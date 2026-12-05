# Hanla Pro 3.0 for DJGPP

**Hanla Pro 3.0** (한라프로 3.0, "Hangul Library Pro") is a Korean (Hangul)
graphics library for DOS written by Inkeon Lim and published by Ganamsa in
1997 for Turbo C 2.0 and Borland C++ 3.x. In Korea it is simply known as
*Hanla Pro* (한라프로). It draws Hangul, Hanja and English text in graphics
modes, takes Hangul keyboard input, and offers windows, a mouse, images and
sprites.

This repository is a port of Hanla Pro 3.0 to **DJGPP** (32-bit protected
mode DOS, DPMI). All the assembly code of the original was rewritten in C. VGA
and SVGA (VESA) are supported.

<p>
<img src="images/hlpro30-books.webp" alt="Hanla Pro 3.0 manuals and CD" height="320">
<img src="images/hlpro30-box.webp" alt="Hanla Pro 3.0 package" height="320">
</p>

*The original package: library reference, update notes, user's guide and the
CD ("100,000 lines of full source code included").*

| Folder | Contents |
|---|---|
| `src/` | The ported library: sources, headers; `make` builds `lib/libhanla.a` |
| `demo/` | The ported examples and the self test `hltest.c` |
| `doc/` | The manual in HTML (Korean), rewritten for this port; open `doc/index.html` |
| `HLPRO30/HLIB/FONTS/` | The font files of the original distribution (some examples load them at run time) |

## Building

The DJGPP cross compiler (`i586-pc-msdosdjgpp-gcc`) and GNU make must be on
the `PATH`.

```
cd src
make            # the library, lib/libhanla.a
cd ../demo
make            # every example into bin/, and the font files copied there
```

The programs need a DPMI host to run: put `CWSDPMI.EXE` into `demo/bin` or
on the DOS path.

Compile your own program like this:

```
i586-pc-msdosdjgpp-gcc -O2 -std=gnu89 -Isrc/include prog.c src/lib/libhanla.a -lm
```

## What stays the same

- Header files, function names, the `inithanlib` macro and the link table /
  selector interface are unchanged. The original examples compile without
  changes (except two null pointer reads) and run.
- Hangul codes (the commercial Johab internal code, conversion to KS C 5601
  and others), the font file format and the image and sprite data formats are
  the same.
- Source files are **Johab encoded**, as in the original. String constants
  must be Johab at run time, so do not convert the sources to UTF-8. A file
  written in UTF-8 can be converted with `python src/tools/u2johab.py in out`.

## Graphics modes

| Init mode | Hangul mode | Notes |
|---|---|---|
| `FIXRESMODE` | `HANDETECT`, `HANVGA640X400` | 640x400, 16 colors |
| `STDMODE` | `HANDETECT`, `HANEGA`, `HANVGA`, `HANVGA320HI` | 640x350/480 16 colors, 320x200 256 colors |
| `HIRESSTDMODE` | all `HANSVGA...` | 16 colors (planar), 256 colors |
| `HICOLSTDMODE` | all `HANHICOL...` | 32K, 64K colors |
| `TRUESTDMODE` | all `HANTRUE...` | 16M colors, 3 or 4 bytes per pixel |

SVGA modes are found in the VESA BIOS by resolution and colors. With VBE 2.0
or later the linear frame buffer is used, otherwise a 64K window with bank
switching; `_usevesalfb = false` forces bank switching. A 16M color mode falls
back to the 3-byte or 4-byte mode if the card has only one of them.

## Differences from the original

- **Not supported**: CGA, Hercules (HGC), Mode X, the BGI modes (`hanbgi.h`,
  `initbgihan` ...), and driving SVGA chipsets without a VESA BIOS.
  Initializing such a mode fails with `ERR_NOTDETECTED`. The nine BGI
  examples are not ported.
- **Interrupt handlers**: there are no `interrupt` functions, `getvect` or
  `setvect`; the examples with interrupt service routines (`ex_timer`: timer,
  `hanterm`, `hanvt100`, `textterm`: serial port) install them with the
  `_go32_dpmi_...` functions and lock their memory.
- **Mouse**: as in the original, the cursor is moved by the mouse interrupt.
  The library gives the mouse driver a DPMI real mode callback (INT 33h
  function 0Ch) and locks the memory of the program. While a device driver
  function of the library is drawing, events wait in a queue and are handled
  when it ends. Setting `_mouipolling = true` before `mou_init` makes the
  library poll the driver instead (then the cursor moves only when the library
  reads the keyboard or the mouse, or when the program calls `hl_idle()`).
- **Integer sizes**: `int` is 32 bits; `word` stays 16 bits. File and buffer
  formats such as the `hgetimage` header keep their 16-bit fields.
- **`clock()`**: returns 18.2 ticks per second (the BIOS timer), as in Turbo C.
- **`hsetbank()`**: returns `NULL` on DPMI hosts without near pointers or while
  the linear frame buffer is in use.
- **Null pointer reads**: harmless in real mode, they are page faults
  (SIGSEGV) under DJGPP. Two were found and fixed in the library and two in
  the examples; more may remain on paths the tests did not reach. A crash
  address can be looked up with `i586-pc-msdosdjgpp-addr2line -f -e prog.exe
  address` (build with `-g`).
- The device drivers always clip to the screen.

## UTF-8 (added in this port)

The library works in Johab. `hanutf8.h` converts strings between Johab and
UTF-8, so programs can read and write UTF-8 text files:

```c
#include "hanutf8.h"

size_t code_hantoutf8(byte *dest, const byte *src, size_t destsize);
size_t code_utf8tohan(byte *dest, const byte *src, size_t destsize);
long   code_hantoucs(byte c1, byte c2);      /* one character -> Unicode */
int    code_ucstohan(long ucs, byte *dest);  /* Unicode -> 1 or 2 bytes  */
```

All 11,172 Hangul syllables and the Hangul letters are converted by
calculation, the KS C 5601 symbols and Hanja through a table generated from
Python's `johab` codec (`tools/mkutf8.py`). `code_utf8tohan` skips a BOM and
joins decomposed Hangul (U+1100..U+11FF); characters with no Johab code become
`?`. See `demo/ex_utf8.c`.

## Source layout (`src/`)

- `handev/` — the new device layer: `devplan.c` (16-color planar),
  `devpack.c` (256 colors, Hi-Color, True-Color), `devlink.c` (switches,
  linkers, link tables), `hlvideo.c` (display memory access, banks, LFB),
  `detect.c`, `misc.c`
- `hansvga/vesa.c` — VESA mode search and setting
- `hanout/`, `hanin/`, `hanmou/`, `hanwout/` — the original C sources,
  converted mechanically by `tools/port.py`. Rewritten by hand:
  `hanout/sys/hlinit.c` (mode setting), `hlpal.c`, `hsetbank.c`, `puterr.c`,
  `hanout/attr/fontattr.c` (character attributes), `hanout/getch/bioskey.c`,
  `hanmou/moui/moui.c`, `hanmou/mou/mevnhand.c`; new: `hanout/code/c_utf8.c`
- `fonts/` — built-in fonts as C arrays, generated from the font files by
  `tools/mkfonts.py`
- `include/hlcompat.h` — 16-bit keywords such as `far` and Turbo C functions
  mapped to DJGPP
- `tools/` — conversion scripts (`port.py`, `patches.py`, `skip.txt`), font
  generation (`mkfonts.py`), the UTF-8 table (`mkutf8.py`), and the
  unattended DOSBox test tools (`autopilot.c`, `runpilot.sh`, `moutest.c`)

`make port` and `make fonts` regenerate the converted sources and the fonts
from the original distribution; they need the complete original `HLPRO30`
folder, which is not in this repository.

## Testing

Tested in DOSBox 0.74 (svga_s3, CWSDPMI):

- `hltest` draws text, attributes, magnification, shapes, images, sprites and
  scrolling in 15 modes and reads the screen back, with both the linear frame
  buffer and bank switching (`-b`).
- 51 examples run unattended with automatic key input (Enter, then Esc)
  without crashes; the screens were checked. Hangul input (2-beolsik) was
  checked with key input too.
- `moutest` feeds mouse events through the driver's callback from the timer
  interrupt while the program draws without calling `hl_idle()`, and checks
  that the cursor follows and leaves no trace.
- `ex_timer` updates its status line from the timer interrupt; `hanterm` and
  `hanvt100` talk to the soft modem of DOSBox (`serial2=modem`) through the
  serial port interrupt (`ATZ` / `OK`).
- The UTF-8 functions give the same result as Python's `johab` codec for
  every Johab code; `ex_utf8` writes and reads back a UTF-8 file in DOSBox.

Not tested: real hardware, a real mouse, 1280x1024 modes, the 24-bit
(3-byte) True-Color mode on screen (DOSBox has none), a real modem or serial
line, `textterm` running (it reads the keyboard with `conio`, which the
automatic keys do not reach; it only builds), and the deeper features of each
example that the automatic keys do not reach.

## Copyright

Hanla Pro 3.0 is Copyright (C) 1990, 1997 Inkeon Lim. The original
`HLPROSRC.DOC` allows users to modify the sources to port them to other
compilers; this port is published with the author's permission. The DJGPP
specific code is provided "as is", without warranty of any kind.
