#!/bin/bash
# Three-way harness: C++23, -O0. ftlc 0.5.5 (FTLC_NOCACHE=1), gcc 16.2.0, clang 23.1.7
# Usage: run3x.sh <file.cpp> <sandbox> [mode]   mode=run (default) | compile
# clang uses libstdc++ 16.2.0 headers (only C++23-capable stdlib on host; c++/11 lacks <expected>/<generator>)
S="$2"; mode="${3:-run}"; f="$1"; name=$(basename "$(dirname "$f")")_$(basename "$f" .cpp); d="$S/$name"; mkdir -p "$d"
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
INC=/mnt/sda1/gccdev/install/include/c++/16.2.0
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
mkdir -p "$S/home" "$S/tmp"
export HOME="$S/home" TMPDIR="$S/tmp"
if [ "$mode" = "compile" ]; then
  FTLC_NOCACHE=1 "$FT" -std=c++23 -O0 -c "$f" -o "$d/ftlc.o" >"$d/ftlc.err" 2>&1; FR=$?
  "$G" -std=c++23 -O0 -c "$f" -o "$d/gcc.o" >"$d/gcc.err" 2>&1; GR=$?
  "$CL" -std=c++23 -O0 -c -isystem $INC -isystem $INC/x86_64-pc-linux-gnu -isystem /usr/include/x86_64-linux-gnu "$f" -o "$d/clang.o" >"$d/clang.err" 2>&1; CR=$?
else
  FTLC_NOCACHE=1 "$FT" -std=c++23 -O0 "$f" -o "$d/ftlc.out" >"$d/ftlc.err" 2>&1; FR=$?
  "$G" -std=c++23 -O0 "$f" -o "$d/gcc.out" >"$d/gcc.err" 2>&1; GR=$?
  "$CL" -std=c++23 -O0 -isystem $INC -isystem $INC/x86_64-pc-linux-gnu -isystem /usr/include/x86_64-linux-gnu \
     "$f" -o "$d/clang.out" -L/mnt/sda1/gccdev/install/lib64 -Wl,-rpath,/mnt/sda1/gccdev/install/lib64 -lstdc++ >"$d/clang.err" 2>&1; CR=$?
fi
echo "== $name"
echo "  compile: gcc=$GR clang=$CR ftlc=$FR"
for t in gcc clang ftlc; do
  if [ "$mode" = "run" ] && [ -x "$d/$t.out" ]; then
    timeout 10 "$d/$t.out" >"$d/$t.out.txt" 2>"$d/$t.run.err"; rr=$?
    echo "  $t run_rc=$rr md5=$(md5sum < "$d/$t.out.txt" | cut -d' ' -f1) out=$(head -c 250 "$d/$t.out.txt" | tr '\n' '|')"
  else
    echo "  $t run=not_run"
  fi
done
for t in gcc clang ftlc; do
  if [ -s "$d/$t.err" ]; then
    echo "  $t err: $(grep -m1 -E 'error|Error|not support|does not' "$d/$t.err" | head -c 220)"
  fi
done
