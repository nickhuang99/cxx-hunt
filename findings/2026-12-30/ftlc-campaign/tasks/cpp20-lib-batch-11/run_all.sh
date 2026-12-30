#!/bin/bash
# Three-way harness for cpp20-lib-batch-11 (C++20 <memory> members): -std=c++20 -O0.
# ftlc 0.5.5 (FTLC_NOCACHE=1) / gcc 16.2.0 / clang 23.1.7 (+ gcc16 libstdc++ headers).
# Usage: run_all.sh <sandbox>   -> writes <sandbox>/records.tsv (one line per case, machine-readable)
set -u
S="$1"; D="$(cd "$(dirname "$0")" && pwd)"
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
GCC16=/mnt/sda1/gccdev/install
export LD_LIBRARY_PATH=$GCC16/lib64
mkdir -p "$S/home" "$S/tmp"; export HOME="$S/home" TMPDIR="$S/tmp"
REC="$S/records.tsv"; : > "$REC"
for feat in "$D"/*/; do
  feat=$(basename "$feat"); f="$D/$feat/case.cpp"
  [ -f "$f" ] || continue
  d="$S/run/$feat"; mkdir -p "$d"; rm -f "$d"/gcc.bin "$d"/clang.bin "$d"/ftlc.bin
  FTLC_NOCACHE=1 "$FT" -std=c++20 -O0 "$f" -o "$d/ftlc.bin" >"$d/ftlc.err" 2>&1; FR=$?
  "$G" -std=c++20 -O0 "$f" -o "$d/gcc.bin" >"$d/gcc.err" 2>&1; GR=$?
  "$CL" -std=c++20 -O0 -nostdinc++ -isystem $GCC16/include/c++/16.2.0 -isystem $GCC16/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem $GCC16/include/c++/16.2.0/backward \
    "$f" -o "$d/clang.bin" -L$GCC16/lib64 -lstdc++ >"$d/clang.err" 2>&1; CR=$?
  line="$feat	$GR	$CR	$FR"
  for t in gcc clang ftlc; do
    case $t in gcc) rc=$GR;; clang) rc=$CR;; ftlc) rc=$FR;; esac
    if [ "$rc" = 0 ] && [ -x "$d/$t.bin" ]; then
      timeout 10 "$d/$t.bin" >"$d/$t.out" 2>"$d/$t.runerr"; rr=$?
      m=$(md5sum < "$d/$t.out" | cut -d' ' -f1)
      line="$line	run=$rr	md5=$m"
    else
      e=$(grep -m1 -E 'error|not support|does not|fatal' "$d/$t.err" | head -c 300 | tr '\t' ' ')
      line="$line	not_run	$e"
    fi
  done
  printf '%s\n' "$line" >> "$REC"
  echo "done $feat"
done
