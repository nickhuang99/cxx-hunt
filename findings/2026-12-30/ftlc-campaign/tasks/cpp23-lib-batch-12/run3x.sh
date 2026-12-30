#!/bin/bash
# run3x.sh <file.cpp> [extra flags...] — three-way matrix for cpp23-lib-batch-12
# -std=c++23 -O0; ftlc with FTLC_NOCACHE=1; clang23 with GCC 16.2.0 libstdc++ headers
# (gcc 16 headers are required: /usr/include/c++/11 lacks <spanstream>, <stacktrace>, out_ptr ...)
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
C16=/mnt/sda1/gccdev/install/include/c++/16.2.0
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
S=${FTLC_SANDBOX:-$(mktemp -d /tmp/ftlc-worker-XXXXXX)}; mkdir -p "$S/home" "$S/tmp"
export HOME=$S/home TMPDIR=$S/tmp
f=$1; shift; base=$(basename "$f" .cpp); d=$S/$(basename $(dirname "$f"))/$base; mkdir -p $d
FTLC_NOCACHE=1 $FT -std=c++23 -O0 "$@" "$f" -o $d/f 2>$d/f.err; fc=$?
$G -std=c++23 -O0 "$@" "$f" -o $d/g -lstdc++exp 2>$d/g.err; gc=$?
$CL -std=c++23 -O0 -isystem $C16 -isystem $C16/x86_64-pc-linux-gnu "$@" "$f" -o $d/c \
   -L/mnt/sda1/gccdev/install/lib64 -L/mnt/sda1/gccdev/install/lib64/../lib/gcc/x86_64-pc-linux-gnu/16.2.0 -lstdc++ -lstdc++exp 2>$d/c.err; cc=$?
echo "gcc_cc=$gc clang_cc=$cc ftlc_cc=$fc"
for k in g c f; do
  if [ -x $d/$k ]; then timeout 10 $d/$k >$d/$k.rout 2>/dev/null; rr=$?; echo "$k run_rc=$rr md5=$(md5sum <$d/$k.rout|cut -d' ' -f1) out=$(head -c200 $d/$k.rout|tr '\n' ' ')"; else echo "$k compile failed: $(grep -m1 -E 'error' $d/$k.err | head -c200)"; fi
done
echo "dir=$d"
