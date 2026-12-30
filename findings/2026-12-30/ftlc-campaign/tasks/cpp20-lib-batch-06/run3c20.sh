#!/bin/bash
# Three-way harness for cpp20-lib-batch-06 (<atomic>, C++20 since members): -std=c++20 -O0.
# ftlc 0.5.5 (FTLC_NOCACHE=1) / gcc 16.2.0 / clang 23.1.7 + gcc16 libstdc++ headers + -latomic.
# Usage: run3c20.sh <case.cpp> <sandbox>
f="$1"; S="$2"; name=$(basename "$(dirname "$f")"); bn=$(basename "$f" .cpp)
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
GCC16=/mnt/sda1/gccdev/install
export LD_LIBRARY_PATH=$GCC16/lib64
mkdir -p "$S/home" "$S/tmp"; export HOME="$S/home" TMPDIR="$S/tmp"
d="$S/out/$name/$bn"; mkdir -p "$d"; rm -f "$d"/gcc.bin "$d"/clang.bin "$d"/ftlc.bin
FTLC_NOCACHE=1 "$FT" -std=c++20 -O0 "$f" -o "$d/ftlc.bin" >"$d/ftlc.err" 2>&1; FR=$?
"$G" -std=c++20 -O0 "$f" -o "$d/gcc.bin" -pthread >"$d/gcc.err" 2>&1; GR=$?
"$CL" -std=c++20 -O0 -nostdinc++ -isystem $GCC16/include/c++/16.2.0 -isystem $GCC16/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem $GCC16/include/c++/16.2.0/backward \
  "$f" -o "$d/clang.bin" -L$GCC16/lib64 -lstdc++ -latomic >"$d/clang.err" 2>&1; CR=$?
echo "$name/$bn"
echo "  compile: gcc=$GR clang=$CR ftlc=$FR"
for t in gcc clang ftlc; do
  case $t in gcc) rc=$GR;; clang) rc=$CR;; ftlc) rc=$FR;; esac
  if [ $rc -eq 0 ] && [ -x "$d/$t.bin" ]; then
    timeout 10 "$d/$t.bin" >"$d/$t.out" 2>"$d/$t.runerr"; rr=$?
    echo "  $t run_rc=$rr md5=$(md5sum < "$d/$t.out" | cut -d' ' -f1) out=$(head -c 250 "$d/$t.out" | tr '\n' '|')"
  else
    echo "  $t run=not_run(cc=$rc) err=$(grep -m1 -E 'error|not support|does not|fatal' "$d/$t.err" | head -c 200)"
  fi
done
