#!/bin/bash
# Three-way harness for batch-05 (C++23 lib DR features): -std=c++23 -O0.
# ftlc 0.5.5 (FTLC_NOCACHE=1) / gcc 16.2.0 / clang 23.1.7.
# clang23 headers: SANDBOX.md §1 says -isystem /usr/include/c++/11 (no <format> there);
# this batch targets libstdc++ 13+ library features, so clang23 is pointed at the
# gcc 16.2.0 headers (-isystem .../include/c++/16.2.0 + arch dir) and lib64 libstdc++.
# (clang 23.1.7 default search list is c++/12 via its gcc-toolchain detection; we
#  override with the gcc16 headers to match the "libstdc++11 heads" intent of newer lib)
# Usage: run3x.sh <case.cpp> <sandbox>
S="$2"; f="$1"; name=$(basename "$(dirname "$f")"); d="$S/$name"; mkdir -p "$d"
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
GCC16=/mnt/sda1/gccdev/install
export LD_LIBRARY_PATH=$GCC16/lib64
mkdir -p "$S/home" "$S/tmp"
export HOME="$S/home" TMPDIR="$S/tmp"
bn=$(basename "$f" .cpp); d="$S/$name/$bn"; mkdir -p "$d"
FTLC_NOCACHE=1 "$FT" -std=c++23 -O0 "$f" -o "$d/ftlc.out" >"$d/ftlc.err" 2>&1; FR=$?
"$G" -std=c++23 -O0 "$f" -o "$d/gcc.out" >"$d/gcc.err" 2>&1; GR=$?
"$CL" -std=c++23 -O0 -isystem $GCC16/include/c++/16.2.0 -isystem $GCC16/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem $GCC16/include/c++/16.2.0/backward \
   "$f" -o "$d/clang.out" -L$GCC16/lib64 -lstdc++ >"$d/clang.err" 2>&1; CR=$?
# also: clang23 with SANDBOX.md §4 c++/11 headers (documents whether feature exists in libstdc++11)
"$CL" -std=c++23 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 \
   "$f" -o "$d/clang11.out" -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ >"$d/clang11.err" 2>&1; C11=$?
echo "$name/$bn"
echo "  compile: gcc=$GR clang=$CR ftlc=$FR clang_c++11hdr=$C11"
for t in ftlc gcc clang clang11; do
  case $t in
    ftlc) rc=$FR;; gcc) rc=$GR;; clang) rc=$CR;; clang11) rc=$C11;;
  esac
  if [ $rc -eq 0 ] && [ -x "$d/$t.out" ]; then
    timeout 10 "$d/$t.out" >"$d/$t.out.txt" 2>"$d/$t.run.err"; rr=$?
    echo "  $t run_rc=$rr md5=$(md5sum < "$d/$t.out.txt" | cut -d' ' -f1) out=$(head -c 250 "$d/$t.out.txt" | tr '\n' '|')"
  else
    echo "  $t run=not_run(compile rc=$rc)"
  fi
done
for t in gcc clang ftlc clang11; do
  case $t in
    ftlc) rc=$FR;; gcc) rc=$GR;; clang) rc=$CR;; clang11) rc=$C11;;
  esac
  if [ $rc -ne 0 ] && [ -s "$d/$t.err" ]; then
    echo "  $t err: $(grep -m1 -E 'error|Error|not support|does not|fatal' "$d/$t.err" | head -c 220)"
  fi
done
