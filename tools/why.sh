#!/bin/bash
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
f="$1"
msg=$(/mnt/sda1/gccdev/install/bin/g++ -std=c++20 -fsyntax-only "$f" 2>&1 | grep -m1 "错误\|error" | sed 's/.*error[:：] //' | cut -c1-60)
printf "%s\t%s\n" "$(basename $f .C)" "$msg"
