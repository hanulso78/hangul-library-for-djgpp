# Makefile of the DJGPP port of the Hanla Pro 3.0 library
#
#   make            build lib/libhanla.a (library and linked-in fonts)
#   make clean      remove the objects and the library
#   make port       repeat the mechanical conversion of the original
#                   sources (developers only, needs Python 3)
#
# Works with the DJGPP cross compiler (i586-pc-msdosdjgpp-gcc) and with a
# native DJGPP on DOS (make CROSS=).

CROSS  = i586-pc-msdosdjgpp-
CC     = $(CROSS)gcc
AR     = $(CROSS)ar
PYTHON = python

# -fno-strict-aliasing: the 16-bit sources cast pointers freely
# -funsigned-char is NOT used: the library uses its own byte type
CFLAGS = -O2 -march=i386 -mtune=i586 -fno-strict-aliasing -fgnu89-inline \
         -std=gnu89 -w -Iinclude -MMD -MP

LIB = lib/libhanla.a

DIRS = handev hansvga \
       hanout/attr hanout/code hanout/coord hanout/font hanout/getch \
       hanout/putch hanout/scr hanout/sys \
       hanin/automata hanin/cursor hanin/getch hanin/str hanin/sys \
       hanmou/meq hanmou/mou hanmou/moui \
       hanwout/wout \
       fonts

SRCS = $(foreach d,$(DIRS),$(wildcard $(d)/*.c))
OBJS = $(patsubst %.c,obj/%.o,$(SRCS))

all: $(LIB)

$(LIB): $(OBJS)
	@rm -f $@
	@echo AR $@
	@$(AR) rcs $@ $(OBJS)

obj/%.o: %.c | obj/dirs.ok
	@echo CC $<
	@$(CC) $(CFLAGS) -c -o $@ $<

# Header dependencies, written by the compiler (-MMD)

-include $(OBJS:.o=.d)

# All output directories are made in one step (safe with make -j)

obj/dirs.ok:
	mkdir -p lib $(addprefix obj/,$(DIRS))
	echo ok > obj/dirs.ok

clean:
	rm -rf obj lib

# Developer targets: regenerate the converted sources and the fonts from
# the original distribution (the hand-written files are never touched)

ORIG = ../HLPRO30

port:
	$(PYTHON) tools/port.py $(ORIG)/HLIBSRC .

fonts:
	$(PYTHON) tools/mkfonts.py $(ORIG)/HLIB/FONTS fonts

# The Unicode table of hanout/code/c_utf8.c (from the Johab codec of Python)

utf8tbl:
	$(PYTHON) tools/mkutf8.py hanout/code/c_utftbl.c

.PHONY: all clean port fonts utf8tbl
