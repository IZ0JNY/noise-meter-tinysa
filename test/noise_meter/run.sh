#!/bin/sh
# Host test of the NOISE METER page: test/noise_meter/run.sh [folder for the pictures]
set -e
here=$(cd "$(dirname "$0")" && pwd); src=$here/../..; out=${1:-$(mktemp -d)}; b=$(mktemp -d)
cp "$src"/continuum.c "$src"/chprintf.c "$src"/Font5x7.c "$src"/Font7x13b.c "$src"/Font10x14.c "$here"/test.c "$here"/stub/*.h "$b"
cp "$src"/ChibiOS/os/hal/lib/streams/chprintf.h "$b"
gcc -O1 -w -DTINYSA4 -I"$b" "$b"/test.c "$b"/chprintf.c "$b"/Font5x7.c "$b"/Font7x13b.c "$b"/Font10x14.c -lm -o "$b"/nm
"$b"/nm "$out"
echo "pictures in $out"
