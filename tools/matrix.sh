#!/bin/bash
# tools/matrix.sh — 兼容包装层（薄 wrapper）
#
# 编译器注册表在 tools/compilers.tsv（本 wrapper 与 zoo.sh 共用唯一数据源）。
# clang 规范集 = 13/14/15/16/17 五个版本，注册表写绝对路径、不依赖 PATH/cwd：
#   clang13 = /usr/local/bin/clang-13 （系统包 13.0.1）
#   clang14..17 = /mnt/sda1/gccdev/clangdev/install/clang-<ver>/bin/clang++ （源码构建）
# install 根 = /mnt/sda1/gccdev/clangdev/install/ —— 独立 237 G 分区（47 G 用/179 G 可用，21%），
# 单版本源码 1.4-1.8 G + build 峰值 >10 G + install 2.4-2.8 G，四版本合计 >40 G 放不进根分区。
# 详见 devdoc/clang-matrix-versions.md 与 tools/compilers.tsv 头部注释。
#
# 历史的 matrix.sh 是 clang 矩阵底座 runner。统一 runner 已经搬到 tools/zoo.sh
# （注册表从内联文本升级为 tools/compilers.tsv，新增结果分类/分歧标注/基线回归）。
# 为避免并排维护两套 runner，本文件只做参数翻译后 exec 到 zoo.sh：
#
#   -c FILE     用例清单   → zoo.sh 从 FILE 读取（通过临时清单传入）
#   -m fsyntax|full        → --syntax-only | --full
#   -C ID[,ID...]          → --compilers ID[,ID...]
#   -t N                   → --timeout N
#   -o DIR                 → --out DIR
#   -s STD                 → --std STD
#   -l                     → --list
#   -h                     → --help
#
# 旧用例清单格式（case-id 路径）与 zoo.sh 完全一致，无需转换。
# 新功能（--diff-baseline / --baseline / 直接 CASE 参数）请直接用 tools/zoo.sh。

set -u
SELF_DIR=$(cd "$(dirname "$0")" && pwd)
ZOO="$SELF_DIR/zoo.sh"

CASES_FILE=""
MODE=""
ONLY=""
TIMEOUT=""
OUT_DIR=""
STD=""
LIST=0

usage() { sed -n '2,26p' "$0" | sed 's/^# \{0,1\}//'; exit 2; }

while getopts "c:m:C:t:o:s:lh" opt; do
  case $opt in
    c) CASES_FILE=$OPTARG ;;
    m) MODE=$OPTARG ;;
    C) ONLY=$OPTARG ;;
    t) TIMEOUT=$OPTARG ;;
    o) OUT_DIR=$OPTARG ;;
    s) STD=$OPTARG ;;
    l) LIST=1 ;;
    h) usage ;;
    *) usage ;;
  esac
done

args=()
case "$MODE" in
  ""|fsyntax) args+=(--syntax-only) ;;
  full) args+=(--full) ;;
  *) echo "matrix: -m 只能是 fsyntax 或 full" >&2; exit 2 ;;
esac
[ -n "$ONLY" ] && args+=(--compilers "$ONLY")
[ -n "$TIMEOUT" ] && args+=(--timeout "$TIMEOUT")
[ -n "$OUT_DIR" ] && args+=(--out "$OUT_DIR")
[ -n "$STD" ] && args+=(--std="$STD")
[ "$LIST" -eq 1 ] && args+=(--list)

# -c FILE：用 CASE 参数把清单内容传入（zoo.sh 的 CASE 解析支持 id=path）
if [ -n "$CASES_FILE" ]; then
  [ -f "$CASES_FILE" ] || { echo "matrix: 找不到用例清单 $CASES_FILE" >&2; exit 3; }
  while read -r id p; do
    case "$id" in ''|\#*) continue ;; esac
    args+=("$id=$p")
  done < <(grep -vE '^[[:space:]]*(#|$)' "$CASES_FILE")
fi

exec "$ZOO" "${args[@]}"
