#!/bin/bash
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
C13=/usr/local/bin/clang++
G16=/mnt/sda1/gccdev/install/bin/g++
G11=/usr/bin/g++
CXXINC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"
f="$1"; n=$(basename "$f" .C)
$G11 -std=c++20 -fsyntax-only "$f" >/dev/null 2>&1; r11=$?
$G16 -std=c++20 -fsyntax-only "$f" >/dev/null 2>&1; r16=$?
$C13 -std=c++20 $CXXINC -fsyntax-only "$f" >/dev/null 2>&1; rc=$?
printf "%s\t%s\t%s\t%s\n" "$r11" "$r16" "$rc" "$n"
