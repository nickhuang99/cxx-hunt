#!/bin/bash
D=/home/nick/workspace/01a2c5c6-8d5a-7cc4-9212-836f7fa6817b/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-10
S=$(head -1 /home/nick/.gopi/sessions/01a2c5c6-8d5a-7cc4-9212-836f7fa6817b/sandbox_path)
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc; G=/mnt/sda1/gccdev/install/bin/g++; CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23; GCC16=/mnt/sda1/gccdev/install
export LD_LIBRARY_PATH=$GCC16/lib64 HOME=$S/home TMPDIR=$S/tmp
for f in "$D"/*/probe_*.cpp; do
  bn=$(basename "$f" .cpp); slug=$(basename "$(dirname "$f")"); d="$S/run/probe/$slug/$bn"; mkdir -p "$d"
  rm -f "$d"/*.bin "$d"/*.out
  FTLC_NOCACHE=1 "$FT" -std=c++20 -O0 "$f" -o "$d/ftlc.bin" >"$d/ftlc.err" 2>&1; FR=$?
  "$G" -std=c++20 -O0 "$f" -o "$d/gcc.bin" -pthread >"$d/gcc.err" 2>&1; GR=$?
  "$CL" -std=c++20 -O0 -nostdinc++ -isystem $GCC16/include/c++/16.2.0 -isystem $GCC16/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem $GCC16/include/c++/16.2.0/backward "$f" -o "$d/clang.bin" -L$GCC16/lib64 -lstdc++ -latomic >"$d/clang.err" 2>&1; CR=$?
  line="$slug/$bn gcc_cc=$GR clang_cc=$CR ftlc_cc=$FR"
  for t in gcc clang ftlc; do
    case $t in gcc) rc=$GR;; clang) rc=$CR;; ftlc) rc=$FR;; esac
    if [ "$rc" = 0 ] && [ -x "$d/$t.bin" ]; then timeout 5 "$d/$t.bin" >"$d/$t.out" 2>/dev/null; rr=$?; line="$line | $t run=$rr out=$(head -c 80 "$d/$t.out"|tr '\n' '|')"; else line="$line | $t ERR=$(grep -m1 error "$d/$t.err"|cut -c1-130)"; fi
  done
  echo "$line"
done
