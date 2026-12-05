#!/bin/bash
# 三编译器差分：gcc16.2 / gcc11.4 / clang13
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
G16=/mnt/sda1/gccdev/install/bin/g++
G11=/usr/bin/g++
C13=/usr/local/bin/clang++
f="$1"; std="${2:--std=c++20}"
for pair in "gcc16.2:$G16" "gcc11.4:$G11" "clang13:$C13"; do
  name="${pair%%:*}"; cc="${pair#*:}"
  out=$("$cc" $std -fsyntax-only "$f" 2>&1)
  rc=$?
  if [ $rc -eq 0 ]; then
    echo "[$name] OK"
  else
    # ICE 检测
    if echo "$out" | grep -qi 'internal compiler error\|段错误\|Segmentation'; then
      echo "[$name] **ICE**"
    else
      echo "[$name] FAIL"
    fi
    echo "$out" | grep -i 'error' | head -3 | sed 's/^/         /'
  fi
done
