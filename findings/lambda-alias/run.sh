#!/bin/bash
# 逐个用例跑三编译器，打印退出码。跑在仓库内，无外部依赖。
cd "$(dirname "$0")"
G16=/mnt/sda1/gccdev/install/bin/g++
G11=/usr/bin/g++
C13=/usr/local/bin/clang++
INC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"
printf "%-40s %-8s %-8s %-8s\n" FILE GCC16 GCC11 CLANG13
for f in *.cxx; do
  a=$($G16 -std=c++20 -fsyntax-only "$f" >/dev/null 2>&1; echo $?)
  b=$($G11 -std=c++20 -fsyntax-only "$f" >/dev/null 2>&1; echo $?)
  c=$($C13 -std=c++20 -fsyntax-only $INC "$f" >/dev/null 2>&1; echo $?)
  printf "%-40s %-8s %-8s %-8s\n" "$f" "$a" "$b" "$c"
done
