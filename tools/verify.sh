#!/bin/bash
# Step B: developer-style verification once the compiler is built+installed.
set -x
ROOT=/home/nick/workspace/gcc16demo
LOG=$ROOT/test.log
exec > >(tee -a "$LOG") 2>&1

GCC=$ROOT/install/bin/gcc
GXX=$ROOT/install/bin/g++

echo "=== A. install identity ==="
$GCC --version
$GXX --version
$GCC -dumpversion
$GCC -print-search-dirs | head -3

echo "=== B. smoke compile (real code, not -h) ==="
mkdir -p $ROOT/smoke && cd $ROOT/smoke || exit 1
cat > hello.cpp <<'EOF'
#include <iostream>
#include <vector>
#include <numeric>
#include <concepts>

template <std::integral T>
T sum(const std::vector<T>& v) { return std::accumulate(v.begin(), v.end(), T{0}); }

int main() {
    std::vector<int> v{1, 2, 3, 4, 5};
    std::cout << "cxx_std=" << __cplusplus << " sum=" << sum(v) << "\n";
    return 0;
}
EOF
$GXX -std=c++23 -O2 -Wall -Wextra -o hello hello.cpp || exit 20
./hello
echo "hello rc=$?"

echo "=== C. single-test repro path (what a bug reporter does) ==="
cat > t.C <<'EOF'
template <class T> struct A { static T arr[]; };
template <class T> T A<T>::arr[3];
template void f<int>(const A<int>::arr);
int main() { return 0; }
EOF
$GXX -std=c++20 -c t.C -o /dev/null 2>&1 | head -5
echo "repro rc=$?"

echo "=== D. run the real DejaGnu testsuite (smallest sample first) ==="
cd $ROOT/build || exit 21
make check-gcc RUNTESTFLAGS="dg.exp" > check-gcc-dg.log 2>&1
echo "check-gcc dg.exp rc=$?"
grep -E '^# of (expected|unexpected|unresolved)' check-gcc-dg.log | head -10
ls gcc/testsuite/gcc/gcc.sum gcc/testsuite/gcc/gcc.log 2>/dev/null

echo "=== E. g++ testsuite (C++ front end, the one nick worked on) ==="
make check-c++ RUNTESTFLAGS="dg.exp" > check-cxx-dg.log 2>&1
echo "check-c++ dg.exp rc=$?"
grep -E '^# of (expected|unexpected|unresolved)' check-cxx-dg.log | head -10
ls gcc/testsuite/g++/g++.sum 2>/dev/null

echo "=== F. summary artifacts ==="
cd $ROOT
for f in build/gcc/testsuite/gcc/gcc.sum build/gcc/testsuite/g++/g++.sum; do
  [ -f "$f" ] && { echo "--- $f"; grep -c '^PASS' "$f"; grep -c '^FAIL' "$f"; }
done
echo "=== DONE $(date) ==="
