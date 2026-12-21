#!/bin/sh
set -eu
src=$1
name=$2
sketch=.build/$name
out=.build/$name-out
mkdir -p "$sketch" "$out"
cp "$src" "$sketch/$name.ino"
set -- --fqbn arduino:avr:uno --jobs 4 --build-path "$PWD/$out" \
    --build-property "runtime.tools.avr-gcc.path=$PWD/.tools/gcc" \
    --build-property "compiler.cpp.extra_flags=-I\"$PWD\""
if [ -d libraries ]; then set -- "$@" --libraries "$PWD/libraries"; fi
sh visualize/cli.sh compile "$@" "$sketch"
.tools/gcc/bin/avr-objcopy -O binary -R .eeprom "$out/$name.ino.elf" ".build/$name.bin"
