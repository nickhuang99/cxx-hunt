#!/bin/bash
# 一键验证 GCC c++/129335 修复（操作员可复制粘贴运行）
# 用法: bash verify-129335.sh
set -u
BUILD=/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/cc1plus
INSTALLED=/mnt/sda1/gccdev/gccs-install/15.3.0/bin/g++
INC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"

# 报者原始例子 (https://www.godbolt.org/z/vqKhr13Mx) —— 触发 ICE 的那条
SRC=/tmp/verify-129335-reporter.C
cat > "$SRC" <<'EOF'
template<class T, int N> struct Span {};
template<class T, int M> struct Ref {};
template<class T, int N, class R> struct Base { Base(Span<T,N>) {} };
template<int M> struct Outer {
  template<class T, int N> struct Io : Base<T,N,Ref<T,M>> { using Base<T,N,Ref<T,M>>::Base; };
  template<class T, int N> Io(Span<T,N>) -> Io<T,N>;
};
template<class T, int N> auto make() { return Outer<0>::Io(Span<T,N>{}); }
int main() { make<int,4>(); }
EOF

echo "=== [红] 未修 g++ 15.3.0 编译报者例子 ==="
"$INSTALLED" -std=c++23 $INC "$SRC" -o /tmp/verify-129335-red.bin >/tmp/vr.out 2>/tmp/vr.err
echo "rc=$?  ICE行:"
grep -i 'internal compiler error' /tmp/vr.err | head -2

echo "=== [绿-编译] 修好的 cc1plus 用系统g++ -B 指向它 ==="
g++ -std=c++23 $INC -B"$(dirname "$BUILD")" -c "$SRC" -o /tmp/verify-129335-green.o >/tmp/vg.out 2>/tmp/vg.err
echo "rc=$?  ICE=$(grep -c 'internal compiler error' /tmp/vg.err)  error=$(grep -c 'error:' /tmp/vg.err)"
echo "确认调用的cc1plus路径:"
g++ -std=c++23 $INC -B"$(dirname "$BUILD")" -v -fsyntax-only "$SRC" 2>&1 | grep -o '/[^ ]*cc1plus' | head -1

echo "=== [绿-链接+运行] ==="
g++ /tmp/verify-129335-green.o -o /tmp/verify-129335-green.bin
echo "link rc=$?"
/tmp/verify-129335-green.bin
echo "run rc=$?"
