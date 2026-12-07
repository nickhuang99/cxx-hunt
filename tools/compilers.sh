#!/bin/bash
# 本机全部可用的 C++ 编译器 —— 唯一登记处。
# 用法: source tools/compilers.sh  然后调用 cc_matrix "<file.C>" [extra flags]
#
# 关键环境（不设则 clang 全部链不上，且 -fsyntax-only 会假装通过）:
#   系统 libstdc++ 的 soname 链只在 /usr/lib/gcc/x86_64-linux-gnu/11 下，
#   clang 自推导 GCC 安装目录会失败，故 -L 与 -isystem 都必须显式给出。
export CC_LIB="-L/usr/lib/gcc/x86_64-linux-gnu/11"
export CC_INC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/lib:${LD_LIBRARY_PATH}

# GCC: 版本|路径   （11.4.0 是系统自带，其余源码构建）
GCC_LIST=(
  "11.4.0|/usr/bin/g++-11"
  "14.4.0|/mnt/sda1/gccdev/gccs-install/14.4.0/bin/g++"
  "15.3.0|/mnt/sda1/gccdev/gccs-install/15.3.0/bin/g++"
  "16.2.0|/mnt/sda1/gccdev/install/bin/g++"
)

# clang: 13-17 源码构建；20-23 是 LLVM 官方 Linux 二进制
CLANG_LIST=(
  "13.0.1|/mnt/sda1/gccdev/clangdev/install/clang-13/bin/clang++"
  "14.0.6|/mnt/sda1/gccdev/clangdev/install/clang-14.0.6/bin/clang++"
  "15.0.7|/mnt/sda1/gccdev/clangdev/install/clang-15.0.7/bin/clang++"
  "16.0.6|/mnt/sda1/gccdev/clangdev/install/clang-16.0.6/bin/clang++"
  "17.0.6|/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang++"
  "20.1.8|/mnt/sda1/gccdev/clangdev/install/clang-20.1.8-bin/LLVM-20.1.8-Linux-X64/bin/clang++"
  "21.1.8|/mnt/sda1/gccdev/clangdev/install/clang-21.1.8-bin/LLVM-21.1.8-Linux-X64/bin/clang++"
  "22.1.8|/mnt/sda1/gccdev/clangdev/install/clang-22.1.8-bin/LLVM-22.1.8-Linux-X64/bin/clang++"
  "23.1.7|/mnt/sda1/gccdev/clangdev/install/clang-23.1.7-bin/LLVM-23.1.7-Linux-X64/bin/clang++"
  "22.1.8-assert|/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++"
  "23.1.7-assert|/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23"
)

# cc_matrix <file> [flags...]  —— 编译+运行，报告运行退出码（判据必须是运行码，不是编译输出）
cc_matrix() {
  local src="$1"; shift
  printf "%-18s %-6s %s\n" "编译器" "编译" "运行rc"
  echo "------------------------------------------"
  for entry in "${GCC_LIST[@]}" "${CLANG_LIST[@]}"; do
    local ver="${entry%%|*}" bin="${entry##*|}"
    [ -x "$bin" ] || { printf "%-18s %s\n" "$ver" "(缺失)"; continue; }
    if "$bin" -std=c++20 $CC_INC "$src" -o /tmp/_ccm_out $CC_LIB "$@" 2>/dev/null; then
      /tmp/_ccm_out; printf "%-18s %-6s %s\n" "$ver" "OK" "$?"
    else
      printf "%-18s %-6s %s\n" "$ver" "拒绝" "-"
    fi
  done
}
