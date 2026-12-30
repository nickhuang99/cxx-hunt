#!/bin/bash
# three-way harness: -std=c++20 -O0; clang uses GCC 16.2.0 libstdc++ headers (gcc16 is the对照 toolchain)
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
C16=/mnt/sda1/gccdev/install/include/c++/16.2.0
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
S=${FTLC_SANDBOX:-/tmp/ftlc-worker-tNXMzh}; mkdir -p "$S/home" "$S/tmp"
export HOME=$S/home TMPDIR=$S/tmp
f=$1; shift; base=$(basename "$f" .cpp); d=$S/out/$base; rm -rf $d; mkdir -p $d
FTLC_NOCACHE=1 $FT -std=c++20 -O0 "$@" "$f" -o $d/f 2>$d/f.err; fc=$?
$G -std=c++20 -O0 "$@" "$f" -o $d/g 2>$d/g.err; gc=$?
$CL -std=c++20 -O0 -isystem $C16 -isystem $C16/x86_64-pc-linux-gnu "$@" "$f" -o $d/c \
   -L/mnt/sda1/gccdev/install/lib64 -L/mnt/sda1/gccdev/install/lib64/../lib/gcc/x86_64-pc-linux-gnu/16.2.0 -lstdc++ 2>$d/c.err; cc=$?
echo "== $base gcc_cc=$gc clang_cc=$cc ftlc_cc=$fc"
for k in g c f; do
  case $k in g) t=gcc; rc=$gc;; c) t=clang; rc=$cc;; f) t=ftlc; rc=$fc;; esac
  if [ "$rc" = 0 ] && [ -x $d/$k ]; then timeout 10 $d/$k >$d/$k.rout 2>$d/$k.rerr; rr=$?
    echo "  $t run_rc=$rr md5=$(md5sum <$d/$k.rout|cut -d' ' -f1) out=$(head -c 300 $d/$k.rout|tr '\n' '|')"
  else echo "  $t compile_failed: $(grep -m1 -E 'error' $d/$k.err | head -c 200)"; fi
done
