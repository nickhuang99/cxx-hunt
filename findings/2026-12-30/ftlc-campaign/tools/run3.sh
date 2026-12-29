#!/bin/bash
# run3.sh <file.cpp> — three-way matrix (compile rc, run rc, stdout)
FT=/mnt/sda2/clangdev/ftlc/bin/ftlc
G=/mnt/sda1/gccdev/install/bin/g++
CL=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
f=$1; d=$(mktemp -d /tmp/rm3.XXXXXX); base=$(basename "$f")
$FT -std=c++23 -O0 "$f" -o $d/f 2>$d/f.err; fc=$?
$G -std=c++23 -O0 "$f" -o $d/g 2>$d/g.err; gc=$?
$CL -std=c++23 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 "$f" -o $d/c -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ 2>$d/c.err; cc=$?
printf "%-44s ftlc cc=%s gcc cc=%s clang cc=%s\n" "$base" "$fc" "$gc" "$cc"
[ $fc -eq 0 ] && [ -x $d/f ] && { $d/f >$d/f.out 2>/dev/null; echo "  ftlc  run=$? out=$(head -c100 $d/f.out | tr '\n' ' ')"; }
[ $gc -eq 0 ] && [ -x $d/g ] && { $d/g >$d/g.out 2>/dev/null; echo "  gcc   run=$? out=$(head -c100 $d/g.out | tr '\n' ' ')"; }
[ $cc -eq 0 ] && [ -x $d/c ] && { $d/c >$d/c.out 2>/dev/null; echo "  clang run=$? out=$(head -c100 $d/c.out | tr '\n' ' ')"; }
[ $fc -ne 0 ] && echo "  ftlc_err=$(head -1 $d/f.err)"
[ $gc -ne 0 ] && echo "  gcc_err=$(grep -m1 error: $d/g.err | head -c120)"
[ $cc -ne 0 ] && echo "  clang_err=$(grep -m1 error: $d/c.err | head -c120)"
echo "  dir=$d"
