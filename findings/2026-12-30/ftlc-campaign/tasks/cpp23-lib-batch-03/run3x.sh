#!/bin/bash
# run3x.sh — this batch's three-way runner (-std=c++23 -O0).
# usage: run3x.sh <case.cpp> [sandbox_dir]
# gcc16 / clang23 / ftlc 0.5.5 with FTLC_NOCACHE=1.
# clang23: default gcc stdlib is 12's on this host; we add -nostdinc++ + gcc16
# headers so clang sees a C++23-capable libstdc++ (same trick as
# cpp23-lang-batch-01's P2186R2 note). Set CLANG_STD=11 to reproduce the old
# /usr/include/c++/11 path instead.
set -u
F=$(readlink -f "$1"); S=${2:-$(mktemp -d /tmp/ftlc-worker-XXXXXX)}
mkdir -p "$S"
BASE=$(basename "$F" .cpp)
G16=/mnt/sda1/gccdev/install
FTLC=/mnt/sda2/clangdev/ftlc/bin/ftlc
GCC=$G16/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
export LD_LIBRARY_PATH=$G16/lib64
if [ "${CLANG_STD:-23}" = "11" ]; then
  CI="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"
  CLINK="-L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++"
else
  CI="-nostdinc++ -isystem $G16/include/c++/16.2.0 -isystem $G16/include/c++/16.2.0/x86_64-pc-linux-gnu"
  CLINK="-L$G16/lib64 -Wl,-rpath,$G16/lib64 -lstdc++"
fi
FTLC_NOCACHE=1 $FTLC -std=c++23 -O0 "$F" -o "$S/$BASE.ftlc" >"$S/$BASE.ftlc.log" 2>&1; fc=$?
$GCC -std=c++23 -O0 "$F" -o "$S/$BASE.gcc" >"$S/$BASE.gcc.log" 2>&1; gc=$?
$CL -std=c++23 -O0 $CI "$F" -o "$S/$BASE.clang" $CLINK >"$S/$BASE.clang.log" 2>&1; cc=$?
echo "file=$(basename "$F") gcc_cc=$gc clang_cc=$cc ftlc_cc=$fc"
for k in gcc clang ftlc; do
  case $k in gcc) c=$gc;; clang) c=$cc;; ftlc) c=$fc;; esac
  b="$S/$BASE.$k"
  if [ $c -eq 0 ] && [ -x "$b" ]; then
    "$b" >"$b.out" 2>"$b.runerr"; r=$?
    echo "$k run_rc=$r out_md5=$(md5sum <"$b.out" | cut -d' ' -f1) out=$(head -c 300 "$b.out")"
  else
    echo "$k compile_fail rc=$c first_err=$(grep -m1 -iE 'error|fatal' "$S/$BASE.$k.log" | head -c 200)"
  fi
done
echo "sandbox=$S"
