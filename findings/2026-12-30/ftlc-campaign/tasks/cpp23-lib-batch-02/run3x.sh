#!/bin/bash
# run3x.sh <case.cpp> <sandbox_dir> — three-way compile+run with -std=c++23 -O0
# gcc 16.2.0 / clang 23.1.7 (with gcc16 libstdc++ headers via -nostdinc++) / ftlc 0.5.5
f=$1; SB=$2; b=$(basename "$f"); o=$SB/out; rm -rf "$o"; mkdir -p "$o"
G16=/mnt/sda1/gccdev/install/include/c++/16.2.0
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++23 -O0 "$f" -o "$o/ftlc.out" >"$o/ftlc.cerr" 2>&1; fcc=$?
/mnt/sda1/gccdev/install/bin/g++ -std=c++23 -O0 "$f" -o "$o/gcc.out" >"$o/gcc.cerr" 2>&1; gcc=$?
/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23 -std=c++23 -O0 -nostdinc++ \
  -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 \
  -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu \
  -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward "$f" -o "$o/clang.out" \
  -L/mnt/sda1/gccdev/install/lib64 -lstdc++ >"$o/clang.cerr" 2>&1; ccc=$?
echo "## $b"
echo "  compile: gcc=$gcc clang=$ccc ftlc=$fcc"
for k in ftlc gcc clang; do
  case $k in ftlc) cc=$fcc;; gcc) cc=$gcc;; clang) cc=$ccc;; esac
  if [ $cc -eq 0 ] && [ -x "$o/$k.out" ]; then
    timeout 20 "$o/$k.out" >"$o/$k.stdout" 2>"$o/$k.stderr"; rr=$?
    md=$(md5sum "$o/$k.stdout" | cut -d' ' -f1)
    echo "  $k run_rc=$rr md5=$md out=$(head -c 300 "$o/$k.stdout" | python3 -c 'import sys;print(repr(sys.stdin.read()))' | head -c 420)"
  else
    echo "  $k run=not_run(compile failed)"
  fi
  if [ $cc -ne 0 ]; then
    echo "  $k err: $(grep -m1 -E 'error|Error' "$o/$k.cerr" | head -c 260)"
  fi
done
