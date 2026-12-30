#!/bin/bash
# Regression guard runner: compile each registry case with ftlc + gcc + clang and compare rc against the registry.
# Usage: run-regression.sh [FTLC_BIN]
set -u
cd "$(dirname "$0")"
FTLC=${1:-/tmp/ftlc-0.5.6/build/stage1-fix}
GCC=/mnt/sda1/gccdev/install/bin/g++
CLANG=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
CINC="-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward -L/mnt/sda1/gccdev/install/lib64 -lstdc++"
tmp=$(mktemp -d /tmp/ftlc-reg-XXXXXX); pass=0; fail=0
while IFS=$'\t' read -r id issue path flags before want_f want_g want_c note; do
  [ "$id" = case_id ] && continue
  FTLC_NOCACHE=1 "$FTLC" $flags "cases/$path" -o "$tmp/a" >/dev/null 2>&1; rf=$?
  LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 "$GCC" $flags "cases/$path" -o "$tmp/g" >/dev/null 2>&1; rg=$?
  "$CLANG" $flags $CINC "cases/$path" -o "$tmp/c" >/dev/null 2>&1; rc=$?
  if [ "$rf" = "$want_f" ] && [ "$rg" = "$want_g" ] && [ "$rc" = "$want_c" ]; then
    echo "PASS $id ftlc=$rf gcc=$rg clang=$rc"; pass=$((pass+1))
  else
    echo "FAIL $id ftlc=$rf(want $want_f) gcc=$rg(want $want_g) clang=$rc(want $want_c)"; fail=$((fail+1))
  fi
done < registry.tsv
echo "regression: pass=$pass fail=$fail"; rm -rf "$tmp"; [ "$fail" -eq 0 ]
