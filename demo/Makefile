# Makefile of the examples of the Hanla Pro 3.0 library (DJGPP port)
#
#   make            build every example into bin/ and copy the font files
#                   there (some examples load fonts at run time)
#   make clean      remove bin/
#
# Build the library first (make in ../src).  The programs need a DPMI host
# to run: put CWSDPMI.EXE into bin/ or somewhere on the DOS path.

CROSS  = i586-pc-msdosdjgpp-
CC     = $(CROSS)gcc
HLDIR  = ../src
FONTS  = ../HLPRO30/HLIB/FONTS

CFLAGS = -O2 -std=gnu89 -w -I$(HLDIR)/include
LIBS   = $(HLDIR)/lib/libhanla.a -lm

# Sources that are parts of another program
PARTS = boxsprit vpcx vpcxsub vpcx16 vpcx256

PROGS = $(filter-out $(PARTS),$(basename $(wildcard *.c)))
EXES  = $(addprefix bin/,$(addsuffix .exe,$(PROGS))) bin/vpcx.exe

all: $(EXES)

bin/%.exe: %.c $(HLDIR)/lib/libhanla.a | bin/dir.ok
	@echo CC $<
	@$(CC) $(CFLAGS) -o $@ $< $(LIBS)

# ex_sprit.c includes boxsprit.c

bin/ex_sprit.exe: boxsprit.c

# The PCX viewer is made of four modules

bin/vpcx.exe: vpcx.c vpcxsub.c vpcx16.c vpcx256.c vpcx.h \
              $(HLDIR)/lib/libhanla.a | bin/dir.ok
	@echo CC vpcx
	@$(CC) $(CFLAGS) -o $@ vpcx.c vpcxsub.c vpcx16.c vpcx256.c $(LIBS)

bin/dir.ok:
	mkdir -p bin
	cp $(FONTS)/*.* bin
	echo ok > bin/dir.ok

clean:
	rm -rf bin

.PHONY: all clean
