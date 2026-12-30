#!/bin/bash
# Consolidated three-way run for cpp20-lib-batch-15 (C++20 <iterator> members/features).
# Usage: gen-results.sh <sandbox>
# Writes <sandbox>/records.tsv (machine-readable) and each <feature>/result.txt.
set -u
S="$1"; D="$(cd "$(dirname "$0")" && pwd)"
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
GCC16=/mnt/sda1/gccdev/install
C16=$GCC16/include/c++/16.2.0
export LD_LIBRARY_PATH=$GCC16/lib64
mkdir -p "$S/home" "$S/tmp"; export HOME="$S/home" TMPDIR="$S/tmp"
REC="$S/records.tsv"; : > "$REC"
for feat in "$D"/*/; do
  feat=$(basename "$feat"); dir="$D/$feat"; f="$dir/case.cpp"
  [ -f "$f" ] || continue
  out="$dir/result.txt"
  {
    echo "# $feat — three-way compile/run, -std=c++20 -O0"
    echo "# ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (gcc16 libstdc++ headers + -nostdinc++)"
    echo "# env: $(uname -sr) ; GCC16=$GCC16"
  } > "$out"
  for f in "$dir"/*.cpp; do
    [ -e "$f" ] || continue
    bn=$(basename "$f" .cpp)
    d="$S/run/$feat/$bn"; mkdir -p "$d"; rm -f "$d"/gcc.bin "$d"/clang.bin "$d"/ftlc.bin
    FTLC_NOCACHE=1 "$FT" -std=c++20 -O0 "$f" -o "$d/ftlc.bin" >"$d/ftlc.err" 2>&1; FR=$?
    "$G" -std=c++20 -O0 "$f" -o "$d/gcc.bin" -pthread >"$d/gcc.err" 2>&1; GR=$?
    "$CL" -std=c++20 -O0 -nostdinc++ -isystem $C16 -isystem $C16/x86_64-pc-linux-gnu -isystem $C16/backward \
      "$f" -o "$d/clang.bin" -L$GCC16/lib64 -lstdc++ -latomic >"$d/clang.err" 2>&1; CR=$?
    echo "-- $bn : gcc_cc=$GR clang_cc=$CR ftlc_cc=$FR" >> "$out"
    line="$feat	$bn	$GR	$CR	$FR"
    for t in gcc clang ftlc; do
      case $t in gcc) rc=$GR;; clang) rc=$CR;; ftlc) rc=$FR;; esac
      if [ "$rc" = 0 ] && [ -x "$d/$t.bin" ]; then
        timeout 10 "$d/$t.bin" >"$d/$t.out" 2>"$d/$t.runerr"; rr=$?
        m=$(md5sum < "$d/$t.out" | cut -d' ' -f1)
        o=$(head -c 200 "$d/$t.out" | tr '\n' '|')
        echo "   $t run_rc=$rr md5=$m out=$o" >> "$out"
        line="$line	$t:run=$rr,md5=$m"
      else
        e=$(grep -m1 -E 'error|not support|does not|fatal' "$d/$t.err" | head -c 240 | tr '\t' ' ')
        echo "   $t run=not_run cc=$rc err_first=$e" >> "$out"
        line="$line	$t:cc=$rc"
      fi
    done
    printf '%s\n' "$line" >> "$REC"
  done
done
echo done
