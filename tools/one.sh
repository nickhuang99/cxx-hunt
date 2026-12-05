#!/bin/bash
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
G16=/mnt/sda1/gccdev/install/bin/g++
G11=/usr/bin/g++
CC1=$(ls /mnt/sda1/gccdev/install/libexec/gcc/*/*/cc1plus)
f="$1"; n=$(basename $f .C)
$G16 -std=c++20 -fsyntax-only "$f" >/tmp/e16 2>&1; r16=$?
$G11 -std=c++20 -fsyntax-only "$f" >/tmp/e11 2>&1; r11=$?
$CC1 -std=c++20 -fsyntax-only "$f" >/tmp/ecc 2>&1; rcc=$?
i16=$(grep -qci "internal compiler error\|编译器内部错误\|段错误" /tmp/e16)
i11=$(grep -qci "internal compiler error\|编译器内部错误\|段错误" /tmp/e11)
icc=$(grep -qci "internal compiler error\|编译器内部错误\|段错误" /tmp/ecc)
# 139 = SIGSEGV
[ "$r16" = 139 ] && i16=1
[ "$r11" = 139 ] && i11=1
[ "$rcc" = 139 ] && icc=1
printf "%s\t%s\t%s\t%s\t%s\t%s\t%s\n" "$r16" "$r11" "$rcc" "$i16" "$i11" "$icc" "$n"
