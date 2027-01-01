#!/bin/bash
source /home/nick/work/cxx-hunt/tools/compilers.sh
cd "$(dirname "$0")/examples"
G=/mnt/sda1/gccdev/install/bin/g++
printf 'case\tstd\tgcc11\tgcc12\tgcc16\tclang13\tclang14\tclang15\tclang16\tclang17\tclang22\tgcc16_run\n' > ../matrix.tsv
for f in ex*.cpp; do
  case "$f" in ex06*|ex07*|ex08*) s=c++26;; *) s=c++23;; esac
  s2=$s; [ "$s" = c++23 ] && s2=c++20
  row="$f\t$s"
  for p in /usr/bin/g++-11 /usr/bin/g++-12 $G; do
    $p -std=$s -fsyntax-only $f >/dev/null 2>&1; row="$row\t$?"
  done
  for p in /mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts/bin/clang++ /mnt/sda1/gccdev/clangdev/build/clang-14.0.6/bin/clang++ /mnt/sda1/gccdev/clangdev/build/clang-15.0.7/bin/clang++ /mnt/sda1/gccdev/clangdev/build/clang-16.0.6/bin/clang++ /mnt/sda1/gccdev/clangdev/build/clang-17.0.6/bin/clang++ /mnt/sda2/clangdev/build/clang-22.1.8/bin/clang++; do
    $p -std=$s2 -fsyntax-only $CC_LIB $CC_INC $f >/dev/null 2>&1; row="$row\t$?"
  done
  LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 $G -std=$s -O1 $f -o /tmp/_bm29 2>/dev/null && LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /tmp/_bm29 >/dev/null 2>&1; row="$row\t$?"
  printf "$row\n" >> ../matrix.tsv
done
