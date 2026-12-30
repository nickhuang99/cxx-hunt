#!/bin/bash
# Consolidated three-way run for cpp20-lib-batch-19 (C++20 memory, 20 members). usage: gen-results.sh <sandbox>
S="$1"; D="$(cd "$(dirname "$0")" && pwd)"
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
GCC16=/mnt/sda1/gccdev/install
export LD_LIBRARY_PATH=$GCC16/lib64
mkdir -p "$S/home" "$S/tmp"; export HOME="$S/home" TMPDIR="$S/tmp"; export TZ=UTC
for feat in "$D"/*/; do
  [ -d "$feat" ] || continue
  feat=$(basename "$feat"); out="$D/$feat/result.txt"
  title=$(head -1 "$D/$feat/verdict.md" 2>/dev/null | sed 's/^# *//')
  {
    echo "# $feat — ${title:-case}"
    echo "# three-way: -std=c++20 -O0 ; ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (gcc16 libstdc++ headers -nostdinc++ -lstdc++) ; TZ=UTC"
    echo "# env: $(FTLC_NOCACHE=1 $FT --version 2>/dev/null | head -1) (source HEAD 04df8fc49ed8) / $($G --version | head -1) / $($CL --version | head -1) / $(uname -sr)"
    echo "# cmd: see cmd.txt"
  } > "$out"
  for f in "$D/$feat"/*.cpp; do
    [ -e "$f" ] || continue
    bn=$(basename "$f" .cpp)
    d="$S/run/$feat/$bn"; mkdir -p "$d"
    FTLC_NOCACHE=1 "$FT" -std=c++20 -O0 "$f" -o "$d/ftlc.bin" >"$d/ftlc.err" 2>&1; FR=$?
    "$G" -std=c++20 -O0 "$f" -o "$d/gcc.bin" -pthread >"$d/gcc.err" 2>&1; GR=$?
    "$CL" -std=c++20 -O0 -nostdinc++ -isystem $GCC16/include/c++/16.2.0 -isystem $GCC16/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem $GCC16/include/c++/16.2.0/backward "$f" -o "$d/clang.bin" -L$GCC16/lib64 -lstdc++ >"$d/clang.err" 2>&1; CR=$?
    echo "-- $bn : gcc_cc=$GR clang_cc=$CR ftlc_cc=$FR" >> "$out"
    for t in gcc clang ftlc; do
      case $t in gcc) rc=$GR;; clang) rc=$CR;; ftlc) rc=$FR;; esac
      if [ "$rc" = 0 ] && [ -x "$d/$t.bin" ]; then
        timeout 20 "$d/$t.bin" >"$d/$t.out" 2>"$d/$t.runerr"; rr=$?
        m=$(md5sum < "$d/$t.out" | cut -d' ' -f1)
        o=$(head -c 400 "$d/$t.out" | tr '\n' '|')
        echo "   $t run_rc=$rr md5=$m out=$o" >> "$out"
      else
        e=$(grep -m1 -E 'error|not support|does not|fatal' "$d/$t.err" | head -c 300)
        echo "   $t run=not_run cc=$rc err_first=$e" >> "$out"
      fi
    done
  done
done
