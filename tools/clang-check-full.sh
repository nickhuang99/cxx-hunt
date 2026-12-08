#!/bin/bash
# 全量 check-clang（lit 源码用例 + gtest 单元用例）跑法，多版本串行。
#
# 为什么必须 tools/clang/test 而不是 ninja check-clang：
#   目标路径 tools/clang/test 会同时装载两个 suite——
#     源码用例 <build>/tools/clang/test/**.{c,cpp,m,mm,test,ll}
#     gtest 用例 <build>/tools/clang/unittests/**（经 test/Unit 引导）
#   ninja check-clang 通常只跑 LIT 过滤后的子集，且不留原始 log，无法复核汇总行。
#
# 判据：只看 llvm-lit 自己的汇总行（Testing Time / Passed / Failed）。
#   **绝不能**把 .lit_test_times.txt 的条数当 Passed：
#   - 它按 suite 的 exec_root 分文件写（test/ 一份、unittests/ 一份），
#     test/ 那份按设计永远没有 Clang-Unit 条目；
#   - 失败用例也会被写进 times（TestTimes.py 写负值但照样写行）。
#
# 用法:
#   tools/clang-check-full.sh <build-root> <evidence-dir> <version> [<version> ...]
# 例:
#   tools/clang-check-full.sh /mnt/sda1/gccdev/clangdev/build /tmp/ev clang-14.0.6 clang-15.0.7
#
# 约束：一次只跑一个版本（14 GB 内存放不下两个大型 lit 运行），故本脚本串行。
set -u

BUILD_ROOT=${1:?build root (contains clang-<v>/ dirs)}
EV=${2:?evidence dir for raw logs}
shift 2
VERS=${*:?at least one version dir name, e.g. clang-14.0.6}

# 用 install/bin/g++（GCC 16.2）构建的 clang，其 gtest 二进制要求 GLIBCXX_3.4.32，
# 而系统 libstdc++ 只到 3.4.30 —— 不设就会让每个 Clang-Unit 报 "version not found"。
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64:/mnt/sda1/gccdev/install/lib

mkdir -p "$EV"
SUM="$EV/SUMMARY.txt"
: > "$SUM"

for v in $VERS; do
  cd "$BUILD_ROOT/$v" || { echo "chdir failed: $BUILD_ROOT/$v" >> "$SUM"; continue; }
  echo "=== START $v $(date -Is) ===" >> "$SUM"
  /usr/bin/time -f "WALL=%e s" /usr/bin/python3 ./bin/llvm-lit -j8 --no-progress-bar \
      --xunit-xml-output "$EV/xunit-$v.xml" \
      tools/clang/test > "$EV/raw-$v-full.log" 2>&1
  echo "=== rc=$? version=$v $(date -Is) ===" >> "$SUM"
  grep -E 'Testing Time|Skipped *:|Unsupported *:|Passed *:|Expectedly Failed|Failed *:|^WALL=' \
      "$EV/raw-$v-full.log" | tail -10 >> "$SUM"
done
echo "=== ALL DONE $(date -Is) ===" >> "$SUM"
