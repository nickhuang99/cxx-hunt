#!/bin/bash
# 8-compiler syntax matrix for cppref examples (same 8 as findings/2026-12-19/cppref5-matrix8.tsv)
declare -A CC
CC[gcc11.4]="/usr/bin/g++-11"
CC[gcc14.4]="/mnt/sda1/gccdev/gccs-install/14.4.0/bin/g++"
CC[gcc15.3]="/mnt/sda1/gccdev/gccs-install/15.3.0/bin/g++"
CC[gcc16.2]="/mnt/sda1/gccdev/install/bin/g++"
CC[clang13.0.1]="/mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts/bin/clang++"
CC[clang17.0.6]="/mnt/sda1/gccdev/clangdev/build/clang-17.0.6/bin/clang++"
CC[clang22.1.8]="/mnt/sda2/clangdev/build/clang-22.1.8/bin/clang++"
CC[clang23.1.7]="/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
ORDER=(gcc11.4 gcc14.4 gcc15.3 gcc16.2 clang13.0.1 clang17.0.6 clang22.1.8 clang23.1.7)
INC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"
LIB="-L/usr/lib/gcc/x86_64-linux-gnu/11"
STD=${STD:-c++20}
echo -e "case\tstd\tgcc11.4\tgcc14.4\tgcc15.3\tgcc16.2\tclang13.0.1\tclang17.0.6\tclang22.1.8\tclang23.1.7"
for f in "$@"; do
  line="$f\t$STD"
  for c in "${ORDER[@]}"; do
    b="${CC[$c]}"
    if "$b" -std=$STD -fsyntax-only $INC $LIB "$f" >/dev/null 2>&1; then line="$line\t0"; else line="$line\t1"; fi
  done
  echo -e "$line"
done
