#!/bin/bash
# 12 用例 × 13 编译器 逐格 rc 矩阵（2026-12-17）
# 用 tools/compilers.sh 的唯一登记处（4 GCC + 9 clang，全本机源码构建；clang 23.1.7 = pristine 重编）
# 注意：clang 需 -isystem 指定 libstdc++ 头 + -L libstdc++ 库（否则 type_traits 假阴性）。
cd "$(dirname "$0")"
REPO=$(cd ../..; echo "$PWD")
export LD_LIBRARY_PATH="${LD_LIBRARY_PATH:-}"
source "$REPO/tools/compilers.sh"
CLANG_LIB="-L/usr/lib/gcc/x86_64-linux-gnu/11"
OUT="matrix-pristine23.tsv"

VER=(); BIN=(); KIND=()
for e in "${GCC_LIST[@]}"; do VER+=("${e%%|*}"); BIN+=("${e##*|}"); KIND+=("gcc"); done
for e in "${CLANG_LIST[@]}"; do VER+=("${e%%|*}"); BIN+=("${e##*|}"); KIND+=("clang"); done

printf "case" > "$OUT"
for v in "${VER[@]}"; do printf "\t%s" "$v" >> "$OUT"; done
printf "\n" >> "$OUT"

for f in *.cxx; do
  printf "%s" "$f" >> "$OUT"
  for i in "${!VER[@]}"; do
    b="${BIN[$i]}"; k="${KIND[$i]}"
    if [ "$k" = "gcc" ]; then
      "$b" -std=c++20 -fsyntax-only "$f" >/dev/null 2>&1; rc=$?
    else
      "$b" -std=c++20 -fsyntax-only $CC_INC $CLANG_LIB "$f" >/dev/null 2>&1; rc=$?
    fi
    printf "\t%d" "$rc" >> "$OUT"
  done
  printf "\n" >> "$OUT"
done
cat "$OUT"
