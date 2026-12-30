#!/bin/bash
# three-way single probe: p3.sh <abs-src> — fresh sandbox, per-compiler fresh run cwd
set -u
SRC="$1"
SB=$(mktemp -d /tmp/ftlc-worker-XXXXXX)
mkdir -p "$SB/home" "$SB/tmp"
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
FTLC=/mnt/sda2/clangdev/ftlc/bin/ftlc
GCC=/mnt/sda1/gccdev/install/bin/g++
CLANG=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
FTLC_NOCACHE=1 HOME=$SB/home TMPDIR=$SB/tmp $FTLC -std=c++17 -O0 "$SRC" -o "$SB/ftlc.out" 2>"$SB/ftlc.err"; echo "ftlc cc=$?"
$GCC -std=c++17 -O0 "$SRC" -o "$SB/gcc.out" 2>"$SB/gcc.err"; echo "gcc cc=$?"
$CLANG -std=c++17 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 "$SRC" -o "$SB/clang.out" -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm 2>"$SB/clang.err"; echo "clang cc=$?"
for k in ftlc gcc clang; do
  if [ -x "$SB/$k.out" ]; then
    mkdir -p "$SB/run_$k"; (cd "$SB/run_$k" && HOME=$SB/home TMPDIR=$SB/tmp "$SB/$k.out" > "$SB/$k.stdout" 2>"$SB/$k.runerr"); echo "$k run=$? md5=$(md5sum < "$SB/$k.stdout" | cut -c1-12)"
  else
    echo "$k no-binary; err: $(grep -m1 -i error "$SB/$k.err")"
  fi
done
for k in ftlc gcc clang; do [ -s "$SB/$k.stdout" ] && { echo "--- $k stdout:"; cat "$SB/$k.stdout"; }; done
for k in ftlc gcc clang; do [ -s "$SB/$k.err" ] && { echo "--- $k stderr(head):"; head -3 "$SB/$k.err"; }; done
echo "sandbox=$SB"
