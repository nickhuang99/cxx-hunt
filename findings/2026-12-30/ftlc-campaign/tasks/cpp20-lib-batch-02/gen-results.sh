#!/bin/bash
# Consolidated three-way run for cpp20-lib-batch-02
# usage: gen-results.sh <sandbox>
S="$1"; D="$(cd "$(dirname "$0")" && pwd)"
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
GCC16=/mnt/sda1/gccdev/install
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
mkdir -p "$S/home" "$S/tmp"
export HOME="$S/home" TMPDIR="$S/tmp"
for feat in "$D"/*/; do
  feat=$(basename "$feat")
  out="$D/$feat/result.txt"
  {
    echo "# $feat"
    echo "env: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / $(uname -sr)"
    echo "cmd: -std=c++20 -O0 three-way (see cmd.txt)"
  } > "$out"
  for f in "$D/$feat"/*.cpp; do
    [ -e "$f" ] || continue
    bn=$(basename "$f" .cpp)
    d="$S/run/$feat/$bn"; rm -rf "$d"; mkdir -p "$d"
    FTLC_NOCACHE=1 "$FT" -std=c++20 -O0 "$f" -o "$d/ftlc.bin" >"$d/ftlc.err" 2>&1; FR=$?
    "$G" -std=c++20 -O0 "$f" -o "$d/gcc.bin" >"$d/gcc.err" 2>&1; GR=$?
    "$CL" -std=c++20 -O0 -nostdinc++ -isystem $GCC16/include/c++/16.2.0 -isystem $GCC16/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem $GCC16/include/c++/16.2.0/backward "$f" -o "$d/clang.bin" -L$GCC16/lib64 -lstdc++ -latomic >"$d/clang.err" 2>&1; CR=$?
    "$CL" -std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 "$f" -o "$d/clang11.bin" -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ >"$d/clang11.err" 2>&1; C11=$?
    echo "-- $bn : gcc_cc=$GR clang_cc=$CR ftlc_cc=$FR clang_c++11hdr=$C11" >> "$out"
    for t in gcc clang ftlc clang11; do
      case $t in
        gcc) rc=$GR;; clang) rc=$CR;; ftlc) rc=$FR;; clang11) rc=$C11;;
      esac
      if [ "$rc" = 0 ] && [ -x "$d/$t.bin" ]; then
        timeout 10 "$d/$t.bin" >"$d/$t.out" 2>"$d/$t.runerr"; rr=$?
        m=$(md5sum < "$d/$t.out" | cut -d' ' -f1)
        o=$(head -c 200 "$d/$t.out" | tr '\n' '|')
        echo "   $t run_rc=$rr md5=$m out=$o" >> "$out"
      else
        e=$(grep -m1 -E 'error|Error|not support|does not|fatal' "$d/$t.err" | head -c 220)
        echo "   $t run=not_run cc=$rc err_first=$e" >> "$out"
      fi
    done
  done
done
echo done
