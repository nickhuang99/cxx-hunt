#!/bin/bash
cd "$(dirname "$0")"
GCC11=/usr/bin/g++-11
GCC14=/mnt/sda1/gccdev/gccs-install/14.4.0/bin/g++
GCC15=/mnt/sda1/gccdev/gccs-install/15.3.0/bin/g++
GCC16=/mnt/sda1/gccdev/install/bin/g++
C13=/usr/local/bin/clang++
C17=/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang++
C23=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang++
INC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"
OUT=matrix-pedantic.tsv
printf "case\tgcc11.4\tgcc14.4\tgcc15.3\tgcc16.2\tclang13.0.1\tclang17.0.6\tclang23.1.7\n" > $OUT
for f in *.cpp; do
  printf "%s" "$f" >> $OUT
  for cc in "$GCC11" "$GCC14" "$GCC15" "$GCC16"; do
    std=c++26; [ "$cc" = "$GCC11" ] && std=c++23
    "$cc" -std=$std -pedantic-errors -fsyntax-only "$f" >/dev/null 2>&1; rc=$?
    printf "\t%d" "$rc" >> $OUT
  done
  for cc in "$C13" "$C17" "$C23"; do
    std=c++26; [ "$cc" = "$C13" ] && std=c++20
    "$cc" -std=$std -pedantic-errors -fsyntax-only $INC "$f" >/dev/null 2>&1; rc=$?
    printf "\t%d" "$rc" >> $OUT
  done
  printf "\n" >> $OUT
done
cat $OUT
