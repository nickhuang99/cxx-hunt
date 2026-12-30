#!/bin/bash
# run3p.sh <file.cpp> <sandbox> : three-way matrix for C++20 -O0 (ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7)
S="$2"; f="$1"; name=$(basename "$(dirname "$f")")_$(basename "$f" .cpp); d="$S/$name"; mkdir -p "$d"
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
mkdir -p "$S/home" "$S/tmp"; export HOME="$S/home" TMPDIR="$S/tmp"
FTLC_NOCACHE=1 "$FT" -std=c++20 -O0 "$f" -o "$d/ftlc.out" >"$d/ftlc.err" 2>&1; fr=$?
"$G" -std=c++20 -O0 "$f" -o "$d/gcc.out" >"$d/gcc.err" 2>&1; gr=$?
"$CL" -std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 "$f" -o "$d/clang.out" -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ >"$d/clang.err" 2>&1; cr=$?
echo "-- $(basename "$f") compile: gcc_cc=$gr clang_cc=$cr ftlc_cc=$fr"
for t in gcc clang ftlc; do
  rc=$([ $t = gcc ] && echo $gr || { [ $t = clang ] && echo $cr || echo $fr; })
  if [ "$rc" = 0 ] && [ -x "$d/$t.out" ]; then
    timeout 10 "$d/$t.out" >"$d/$t.out.txt" 2>"$d/$t.run.err"; rr=$?
    echo "$t: run_rc=$rr md5=$(md5sum < "$d/$t.out.txt" | cut -d' ' -f1) out='$(head -c 220 "$d/$t.out.txt" | tr '\n' '|')'"
  else echo "$t: run=not_run"; fi
done
for t in gcc clang ftlc; do
  [ -s "$d/$t.err" ] && echo "$t err: $(grep -m1 -E 'error|Error|not support|does not|warning' "$d/$t.err" | head -c 220)"
done
