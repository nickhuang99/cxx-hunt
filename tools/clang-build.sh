#!/bin/bash
# tools/clang-build.sh — 从源码构建一个 clang 版本：下载 → 解包 → configure → build → install → check-clang
#
# 每一步的实际数字写进 $LOGDIR/，供 devdoc/clang-matrix-recipe.md 直接引用。
#
# 用法：
#   tools/clang-build.sh 14.0.6                      # 全流程（默认 g++-11 构建 LLVM 自己）
#   CXX_BUILD=/mnt/sda1/gccdev/install/bin/g++ tools/clang-build.sh 17.0.6
#   tools/clang-build.sh 17.0.6 --until configure    # 只跑到 configure 就停（分次执行/冒烟验证）
#   重跑同一版本会自动跳过已完成阶段（成功即写 $LOGDIR/.done.<phase>；要真重跑就删该标记）
#
# 阶段：download extract configure build install test
# 退出码：0 = 全部成功；非零 = 该阶段失败（日志里保留原文）
#
# 关键事实（实测，见 devdoc/clang-matrix-recipe.md）：
#   * github.com 直连在本机 000（连接超时）；必须走 ghfast.top 代理前缀。
#   * 14/15/16/17 四个版本 GitHub release 上 **两种 tarball 都存在**：
#     llvm-<v>.src.tar.xz（分仓单包，只有 llvm/）与 llvm-project-<v>.src.tar.xz（monorepo，含 clang/）。
#     `-DLLVM_ENABLE_PROJECTS=clang` 需要 clang/ 同树，所以一律用 llvm-project-<v>.src.tar.xz。
#   * 不用 sudo；全部产物落在 /mnt/sda1/gccdev/clangdev/（nick 可写）。

set -u
set -o pipefail

VER=${1:-}
shift || true
UNTIL_PHASE=test
[ -n "$VER" ] || { echo "usage: $0 <ver, e.g. 14.0.6> [--until <phase>]" >&2; exit 2; }
while [ $# -gt 0 ]; do case $1 in
  --until) UNTIL_PHASE=${2:-test}; shift 2 ;;
  *) shift ;;
esac; done
stop_after() { [ "$1" = "$UNTIL_PHASE" ] && { echo "=== --until $UNTIL_PHASE 达成，停止"; exit 0; }; }

ROOT=/mnt/sda1/gccdev/clangdev
SRC=$ROOT/src
BLD=$ROOT/build/clang-$VER
PREFIX=$ROOT/install/clang-$VER
NAME=llvm-project-$VER.src
TARBALL=$NAME.tar.xz
LOGDIR=${CLANG_BUILD_LOG:-/home/nick/.gopi/sessions/01a2484c-dcad-775e-ac07-d9c7dc12728a/clang-build-$VER}
PROXY=${LLVM_PROXY:-https://ghfast.top/}
BASE=https://github.com/llvm/llvm-project/releases/download/llvmorg-$VER

# 构建 LLVM 自身的编译器：默认系统 g++-11（稳）；要换 GCC 16.2 就导出 CXX_BUILD
CXX_BUILD=${CXX_BUILD:-/usr/bin/g++-11}
CC_BUILD=${CC_BUILD:-/usr/bin/gcc-11}
JOBS=${JOBS:-$(nproc)}

mkdir -p "$SRC" "$BLD" "$PREFIX" "$LOGDIR" || exit 2

phase_done() { [ -e "$LOGDIR/.done.$1" ]; }
mark() { date -Is > "$LOGDIR/.done.$1"; }
echo "=== clang-$VER  $(date -Is)"
echo "    src     : $SRC/$NAME"
echo "    build   : $BLD"
echo "    prefix  : $PREFIX"
echo "    logs    : $LOGDIR"
echo "    builder : $CXX_BUILD"
echo "    jobs    : $JOBS"

# ---------------------------------------------------------------- 1. download
if ! phase_done download; then
  if [ ! -s "$SRC/$TARBALL" ]; then
    echo "--- download $TARBALL via $PROXY"
    curl -fL --retry 3 --retry-delay 3 -m 3600 -o "$SRC/$TARBALL.part" "$PROXY$BASE/$TARBALL" \
      2> "$LOGDIR/download.err" || { echo "download FAILED (see $LOGDIR/download.err)" >&2; exit 10; }
    mv "$SRC/$TARBALL.part" "$SRC/$TARBALL"
  fi
  { echo "file  $TARBALL"
    echo "bytes $(stat -c%s "$SRC/$TARBALL")"
    echo "sha256 $(sha256sum "$SRC/$TARBALL" | cut -d' ' -f1)"
    echo "at    $(date -Is)"; } | tee "$LOGDIR/download.txt"
  mark download
  stop_after download
else echo "--- download: 已有"; fi

# ---------------------------------------------------------------- 2. extract
if ! phase_done extract; then
  if [ ! -d "$SRC/$NAME" ]; then
    echo "--- extract $TARBALL"
    tar -xf "$SRC/$TARBALL" -C "$SRC" || { echo "extract FAILED" >&2; exit 11; }
  fi
  du -sh "$SRC/$NAME" | tee "$LOGDIR/extract.txt"
  mark extract
  stop_after extract
else echo "--- extract: 已有"; fi

# ---------------------------------------------------------------- 3. configure
CMAKE_ARGS=(
  -G Ninja
  -DCMAKE_BUILD_TYPE=Release
  -DLLVM_ENABLE_PROJECTS=clang
  -DLLVM_TARGETS_TO_BUILD=X86
  -DLLVM_ENABLE_ASSERTIONS=ON
  -DLLVM_INCLUDE_TESTS=ON
  -DLLVM_INCLUDE_EXAMPLES=OFF
  -DLLVM_INCLUDE_BENCHMARKS=OFF
  -DLLVM_BUILD_TESTS=ON
  -DCMAKE_INSTALL_PREFIX="$PREFIX"
  -DLLVM_USE_LINKER=gold
  -DCMAKE_C_COMPILER="$CC_BUILD"
  -DCMAKE_CXX_COMPILER="$CXX_BUILD"
)
if ! phase_done configure; then
  echo "--- configure"
  { echo "cmdline: cmake ${CMAKE_ARGS[*]} -S $SRC/$NAME/llvm -B $BLD"
    /usr/bin/time -v cmake "${CMAKE_ARGS[@]}" -S "$SRC/$NAME/llvm" -B "$BLD" ; } > "$LOGDIR/configure.log" 2>&1
  rc=$?
  grep -E '^(CMake Error|-- Configuring (done|incomplete))|Elapsed \(wall clock\)|Maximum resident' "$LOGDIR/configure.log" | tee "$LOGDIR/configure.summary"
  echo "configure rc=$rc"
  [ $rc -eq 0 ] || { echo "configure FAILED — $LOGDIR/configure.log" >&2; exit 12; }
  mark configure
  stop_after configure
else echo "--- configure: 已有"; fi

# ---------------------------------------------------------------- 4. build
if ! phase_done build; then
  echo "--- build (-j$JOBS)  $(date -Is)"
  /usr/bin/time -v ninja -C "$BLD" -j "$JOBS" clang \
    > "$LOGDIR/build.log" 2>&1
  rc=$?
  grep -E 'Elapsed \(wall clock\)|Maximum resident set size|Exit status' "$LOGDIR/build.log" | tee "$LOGDIR/build.summary"
  tail -3 "$LOGDIR/build.log"
  echo "build rc=$rc  $(date -Is)"
  [ $rc -eq 0 ] || { echo "build FAILED — $LOGDIR/build.log" >&2; exit 13; }
  mark build
  stop_after build
else echo "--- build: 已有"; fi

# ---------------------------------------------------------------- 5. install
if ! phase_done install; then
  echo "--- install -> $PREFIX"
  /usr/bin/time -v ninja -C "$BLD" install > "$LOGDIR/install.log" 2>&1 || { echo "install FAILED" >&2; exit 14; }
  du -sh "$PREFIX" | tee "$LOGDIR/install.txt"
  "$PREFIX/bin/clang++" --version 2>&1 | head -2 | tee "$LOGDIR/version.txt"
  mark install
  stop_after install
else echo "--- install: 已有"; fi

# ---------------------------------------------------------------- 6. check-clang
if ! phase_done test; then
  echo "--- check-clang  $(date -Is)"
  # 结果文件是流式追加的：跑完再看 Summary 块，中途 grep 得到空不等于失败
  /usr/bin/time -v ninja -C "$BLD" -j "$JOBS" check-clang > "$LOGDIR/check-clang.log" 2>&1
  rc=$?
  echo "check-clang rc=$rc  $(date -Is)"
  TESTDIR=$(find "$BLD" -name 'Testing' -type d -maxdepth 4 2>/dev/null | head -1)
  [ -n "$TESTDIR" ] && grep -E '^(Testing Time|  Expectedly|  Unsupported|  Unresolved|  Unexpectedly|  # of )' \
      "$TESTDIR"/Temporary/LastTest.log 2>/dev/null | tail -20 | tee "$LOGDIR/check-clang.summary"
  { echo "check-clang rc=$rc"
    echo "unexpected-failures line:"
    grep -h 'Unexpectedly Failed Tests\|unexpected failures' "$BLD"/tools/clang/test/Testing/Temporary/LastTest.log 2>/dev/null | head -3
    grep -h '^  Expectedly Failed\|^  Unexpectedly Failed\|^  # of ' "$BLD"/tools/clang/test/Testing/Temporary/LastTest.log 2>/dev/null | head -20
  } | tee -a "$LOGDIR/check-clang.summary"
  mark test
  stop_after test
else echo "--- test: 已有"; fi

echo "=== clang-$VER DONE $(date -Is)  — 日志：$LOGDIR"
