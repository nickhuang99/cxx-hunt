#!/bin/bash
# clang 开发循环 —— 改一行源码，到看见行为变化，全过程。
#
#   tools/clang-dev-loop.sh <src-tree> <build-dir> <test.C> [期望rc]
#
# 关键实测结论（2026-12-07）：
#   改 SemaTemplateInstantiate.cpp 一个文件 = 4 个 ninja 步骤（编 1 个 .o、
#   静态库 1 次、链接 clang-23 1 次）+ 符号链接，约 60-90 秒。
#   无需重建整个 LLVM，因此"改-编-验"是一个可用的循环，不是一次性赌注。
set -u
SRC=${1:?源码树}; BUILD=${2:?构建目录}; TEST=${3:?用例}; WANT=${4:-0}

CLANG="$BUILD/bin/clang-23"
[ -x "$CLANG" ] || { echo "找不到 $CLANG"; exit 1; }

echo "=== 1. 增量构建 ==="
( cd "$BUILD" && ninja clang 2>&1 | tail -3 ) || { echo "构建失败"; exit 1; }

echo "=== 2. 编译用例 ==="
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/lib
INC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"
LIB="-L/usr/lib/gcc/x86_64-linux-gnu/11"
OUT=$(mktemp /mnt/sda2/clangdev/_probe/out.XXXXXX)
if ! "$CLANG" -std=c++20 $INC "$TEST" -o "$OUT" $LIB; then
  echo "=== 2b. 编译失败（这本身可能是期望结果）==="
  exit 1
fi

echo "=== 3. 运行，取退出码（判据只能是运行码）==="
"$OUT"; RC=$?
echo "运行 rc=$RC  期望 rc=$WANT"
if [ "$RC" -eq "$WANT" ]; then echo "✅ 符合期望"; exit 0; fi
echo "❌ 不符合期望"; exit 1
