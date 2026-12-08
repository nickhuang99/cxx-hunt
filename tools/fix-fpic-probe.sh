#!/usr/bin/env bash
# fix-fpic-probe.sh — 修 LLVM/Clang 构建目录 "-fPIC is not supported" 导致的
# libclang.so 链接失败（症状：relocation R_X86_64_TPOFF32 ... recompile with -fPIC，
# 于是 c-index-test 等依赖 libclang.so 的工具建不出来，lit 里报 command not found）。
#
# 根因三级（缺一不可）：
#   1) CMAKE_{C,CXX}_FLAGS 里被注入了 -L/usr/lib/gcc/...（一个只对链接有意义的 flag）；
#   2) HandleLLVMOptions.cmake 用 check_{c,cxx}_compiler_flag("-fPIC") 探测，该探测加
#      -Werror；只编译不链接时那条 -L 触发 -Wunused-command-line-argument → error
#      → 判 "-fPIC 不支持"，全局不加 -fPIC；
#   3) 失败结论被缓存进 CMakeCache.txt 的 CXX_SUPPORTS_FPIC:INTERNAL= 与
#      C_SUPPORTS_FPIC:INTERNAL=（空值），此后 `cmake .` 直接复用旧结论。
#      —— 所以只删 -L 而不删这两行缓存，修不好（本脚本存在的全部理由）。
#
# 用法：fix-fpic-probe.sh [BUILD_DIR]
#   默认 BUILD_DIR=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7
# 退出码：0 = 修好并已验证（build.ninja 里带 -fPIC）；1 = 仍失败（打印原因）
set -u

BUILD_DIR="${1:-/mnt/sda1/gccdev/clangdev/build/clang-23.1.7}"
CXXINC='-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -Wno-unused-command-line-argument'

[ -f "$BUILD_DIR/CMakeCache.txt" ] || { echo "no CMakeCache.txt in $BUILD_DIR" >&2; exit 1; }
cd "$BUILD_DIR" || exit 1
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64:/mnt/sda1/gccdev/install/lib

echo "== before =="
echo "cache_flag: $(grep -E '^LLVM_ENABLE_PIC' CMakeCache.txt || echo MISSING)"
echo "ninja_fPIC_count: $(grep -c fPIC build.ninja 2>/dev/null || echo 0)"

# 1) 让 flags 不再带那条只用于链接的 -L，并吞掉 unused-argument 警告
cmake . -DCMAKE_C_FLAGS="$CXXINC" -DCMAKE_CXX_FLAGS="$CXXINC" >/tmp/fpic-step1.log 2>&1 \
  || { echo "cmake (step 1) failed; see /tmp/fpic-step1.log" >&2; tail -5 /tmp/fpic-step1.log >&2; exit 1; }

# 2) 关键：删掉被缓存的失败探测结果，逼 CMake 重测
sed -i '/^CXX_SUPPORTS_FPIC:INTERNAL=/d; /^C_SUPPORTS_FPIC:INTERNAL=/d' CMakeCache.txt
cmake . >/tmp/fpic-step2.log 2>&1 \
  || { echo "cmake (step 2) failed; see /tmp/fpic-step2.log" >&2; tail -5 /tmp/fpic-step2.log >&2; exit 1; }

# 3) 验收：只看 build.ninja 里真实编译命令，不看 cache 里的 LLVM_ENABLE_PIC
warn=$(grep -c 'fPIC is not supported' /tmp/fpic-step2.log)
obj_pic=$(grep -m1 -A6 'obj\.clangBasic\.dir/FileManager\.cpp\.o:' build.ninja | grep -c -- '-fPIC')
total=$(grep -c fPIC build.ninja)

echo "== after =="
echo "warn_'-fPIC is not supported': $warn   (want 0)"
echo "FileManager.cpp.o has -fPIC:     $obj_pic   (want 1)"
echo "build.ninja fPIC occurrences:     $total   (was ~41 when broken; ~4956 when fixed)"

if [ "$warn" -eq 0 ] && [ "$obj_pic" -ge 1 ]; then
  echo "OK: -fPIC is now effective. Next: ninja -j6 c-index-test  (recompiles ALL targets)"
  exit 0
fi
echo "FAILED: -fPIC still not effective. 若 step2 仍打印 'not supported'，检查" >&2
echo "  CMAKE_CXX_FLAGS 是否还含 -L（cmake 会重新写回 cache），以及探针原始报错：" >&2
echo "  grep -A8 'CXX_SUPPORTS_FPIC' CMakeFiles/CMakeError.log" >&2
exit 1
