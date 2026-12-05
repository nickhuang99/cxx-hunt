#!/bin/bash
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
f="$1"
out16=$(/mnt/sda1/gccdev/install/bin/g++ -std=c++20 -fsyntax-only "$f" 2>&1)
out11=$(/usr/bin/g++ -std=c++20 -fsyntax-only "$f" 2>&1)
i16=0; i11=0
echo "$out16" | grep -qi "internal compiler error\|内部错误\|段错误\|Segmentation" && i16=1
echo "$out11" | grep -qi "internal compiler error\|内部错误\|段错误\|Segmentation" && i11=1
if [ "$i16" = 1 ] || [ "$i11" = 1 ]; then
  printf "ICE gcc16=%s gcc11=%s  %s\n" "$i16" "$i11" "$(basename $f .C)"
fi
