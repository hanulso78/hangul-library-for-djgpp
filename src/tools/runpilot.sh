#!/bin/bash
# Build the given demo programs with the autopilot and run them unattended
# in DOSBox (developer aid).  Screens (*.BMP) and messages (*.ERR) are left
# in the run directory.
#
# usage: [EXTRA_SRC="more.c ..."] runpilot.sh <run dir> <timeout seconds> program[:arguments]...
#        (program names without .c, relative to the demo directory)

DEVSYS=${DEVSYS:-/d/Works/dos-dev-system}
export PATH=$DEVSYS/djgpp/bin:$PATH
HERE=$(cd "$(dirname "$0")" && pwd)
SRC=$HERE/..
DEMO=$SRC/../demo
RUN=$1; TMO=$2; shift 2

mkdir -p "$RUN"
cp "$DEVSYS"/work/castle/CWSDPMI.EXE "$RUN"/ 2>/dev/null
cp "$SRC"/../HLPRO30/HLIB/FONTS/* "$RUN"/
rm -f "$RUN"/*.BMP "$RUN"/*.ERR "$RUN"/*.OUT "$RUN"/RUN.LOG "$RUN"/*.exe

CC="i586-pc-msdosdjgpp-gcc -O2 -w -std=gnu89 -I$SRC/include"
$CC -c -o "$RUN"/autopilot.o "$HERE"/autopilot.c || exit 1

{
    echo "@echo off"
    for spec in "$@"; do
        p=${spec%%:*}                   # "name:arguments"
        args=""
        [ "$spec" != "$p" ] && args=${spec#*:}
        extra=""
        [ "$p" = vpcx ] && extra="$DEMO/vpcxsub.c $DEMO/vpcx16.c $DEMO/vpcx256.c"
        extra="$extra $EXTRA_SRC"      # more sources, from the environment
        src="$DEMO/$p.c"
        [ -f "$src" ] || src="$HERE/$p.c"   # or a test program in src/tools
        if $CC -o "$RUN/$p.exe" "$src" $extra "$RUN"/autopilot.o \
               "$SRC"/lib/libhanla.a -lm 2>"$RUN/$p.cc"; then
            echo "echo $p >> RUN.LOG"
            echo "$p $args > $p.OUT"
        else
            echo "build failed: $p" >&2
        fi
    done
    echo "echo ALLDONE >> RUN.LOG"
} | sed 's/$/\r/' > "$RUN"/RUNALL.BAT

CONF=$RUN/pilot.conf
sed '/^\[autoexec\]/,$d' "$DEVSYS"/dosbox/dosbox.conf > "$CONF"
# SERIAL2=modem (for instance) gives COM2 the soft modem of DOSBox
[ -n "$SERIAL2" ] && sed -i "s/^serial2=.*/serial2=$SERIAL2/" "$CONF"
printf '[autoexec]\n@echo off\nmount c "%s"\nc:\ncall runall.bat\nexit\n' \
       "$(cygpath -w "$RUN")" >> "$CONF"

cd "$DEVSYS"/dosbox
SDL_VIDEODRIVER=dummy timeout "$TMO" ./dosbox.exe -conf "$(cygpath -w "$CONF")" \
    -noconsole
echo "dosbox exit $?"
tr -d '\r' < "$RUN"/RUN.LOG | tr '\n' ' '
echo
