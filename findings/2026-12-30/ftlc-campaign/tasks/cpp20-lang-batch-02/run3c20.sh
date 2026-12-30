#!/bin/bash
# Three-way harness for cpp20-lang-batch-02: -std=c++20 -O0
# Usage: run3c20.sh <case.cpp> <sandbox>
S="$2"; f="$1"
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
mkdir -p "$S/home" "$S/tmp" "$S/out"
export HOME="$S/home" TMPDIR="$S/tmp"
bn=$(basename "$f" .cpp); name=$(basename "$(dirname "$f")"); d="$S/out/$name/$bn"; rm -rf "$d"; mkdir -p "$d"
FTLC_NOCACHE=1 "$FT" -std=c++20 -O0 "$f" -o "$d/ftlc.out" >"$d/ftlc.err" 2>&1; FR=$?
"$G" -std=c++20 -O0 "$f" -o "$d/gcc.out" >"$d/gcc.err" 2>&1; GR=$?
"$CL" -std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 \
   "$f" -o "$d/clang.out" -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ >"$d/clang.err" 2>&1; CR=$?
echo "== $bn : gcc_cc=$GR clang_cc=$CR ftlc_cc=$FR"
for t in gcc clang ftlc; do
  case $t in gcc) rc=$GR;; clang) rc=$CR;; ftlc) rc=$FR;; esac
  if [ "$rc" = 0 ] && [ -x "$d/$t.out" ]; then
    timeout 10 "$d/$t.out" >"$d/$t.out.txt" 2>"$d/$t.run.err"; rr=$?
    echo "  $t run_rc=$rr md5=$(md5sum < "$d/$t.out.txt" | cut -d' ' -f1) out=$(head -c 250 "$d/$t.out.txt" | tr '\n' '|')"
  else
    echo "  $t run=not_run(compile failed) err: $(grep -m1 -E 'error|Error|not support|does not' "$d/$t.err" | head -c 200)"
  fi
done
