#!/bin/bash
# run3x.sh <feature-dir-name> <case-file(relative to feature dir)> <sandbox>
# Three-way harness for cpp23-lib-batch-06: -std=c++23 -O0
# ftlc 0.5.5 (FTLC_NOCACHE=1) / gcc 16.2.0 / clang 23.1.7 (gcc 16.2.0 libstdc++ headers)
# Appends the matrix block into <feature>/result.txt (caller appends the header/verdict bits).
B=/home/nick/workspace/01a2c583-f011-75ab-b239-3b1963d97e5a/findings/2026-12-30/ftlc-campaign/tasks/cpp23-lib-batch-06
name="$1"; f="$2"; S="$3"                     # f relative to $B/$name
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
GCC16=/mnt/sda1/gccdev/install
export LD_LIBRARY_PATH=$GCC16/lib64
mkdir -p "$S/home" "$S/tmp"; export HOME="$S/home" TMPDIR="$S/tmp"
src="$B/$name/$f"; base=$(basename "$f" .cpp)
d="$S/$name/$base"; mkdir -p "$d"
FTLC_NOCACHE=1 "$FT" -std=c++23 -O0 "$src" -o "$d/ftlc.out" >"$d/ftlc.err" 2>&1; FR=$?
"$G" -std=c++23 -O0 "$src" -o "$d/gcc.out" >"$d/gcc.err" 2>&1; GR=$?
"$CL" -std=c++23 -O0 -isystem $GCC16/include/c++/16.2.0 -isystem $GCC16/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem $GCC16/include/c++/16.2.0/backward \
  "$src" -o "$d/clang.out" -L$GCC16/lib64 -lstdc++ >"$d/clang.err" 2>&1; CR=$?
"$CL" -std=c++23 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 \
  "$src" -o "$d/clang11.out" -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ >"$d/clang11.err" 2>&1; C11=$?
echo "[$name/$base] compile: gcc=$GR clang=$CR ftlc=$FR clang_c++11hdr=$C11"
for t in gcc clang ftlc clang11; do
  case $t in gcc) rc=$GR;; clang) rc=$CR;; ftlc) rc=$FR;; clang11) rc=$C11;; esac
  if [ $rc -eq 0 ] && [ -x "$d/$t.out" ]; then
    timeout 10 "$d/$t.out" >"$d/$t.out.txt" 2>/dev/null; rr=$?
    echo "  $t run_rc=$rr md5=$(md5sum < "$d/$t.out.txt" | cut -d' ' -f1) out=$(head -c 240 "$d/$t.out.txt" | tr '\n' '|')"
  else
    echo "  $t run=not_run(cc=$rc)"
  fi
done
for t in gcc clang ftlc clang11; do
  case $t in gcc) rc=$GR;; clang) rc=$CR;; ftlc) rc=$FR;; clang11) rc=$C11;; esac
  if [ $rc -ne 0 ] && [ -s "$d/$t.err" ]; then
    echo "  $t err: $(grep -m1 -E 'error|Error|not support|does not|fatal' "$d/$t.err" | head -c 240)"
  fi
done
