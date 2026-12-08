#!/bin/bash
# tools/lit-fail-repro.sh — 对每个 FAIL 单独复跑一次并留原始日志
#
# 为什么必须复跑：并行 lit 运行里的 FAIL 可能受并发/资源竞争影响；
# 单条复跑是「这条用例本身确实红」的唯一证据。禁止只凭并行日志下结论。
#
# 用法:
#   tools/lit-fail-repro.sh <lit-log> <out-dir>
#
# 输出:
#   <out-dir>/repro-<n>-<name>.log   每条用例的单跑原始日志
#   <out-dir>/repro-summary.tsv      name<TAB>verdict(单独跑的结果)
set -u
LOG=${1:?lit log}
OUT=${2:?out dir}
SRC=/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src
BUILD=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7
mkdir -p "$OUT"
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64:/mnt/sda1/gccdev/install/lib

n=0
: > "$OUT/repro-summary.tsv"
grep -E '^FAIL: ' "$LOG" | sed -E 's/^FAIL: //; s/ \([0-9]+ of [0-9]+\)$//' > "$OUT/fails.txt"

while IFS= read -r full; do
  n=$((n+1))
  suite=${full%% :: *}
  name=${full#* :: }
  if [ "$suite" != "Clang" ]; then
    # Clang-Unit 是 gtest shard，单跑用 --gtest_filter 而不是 lit 单文件
    filter=$(echo "$name" | sed -E 's|^\./AllClangUnitTests/||')
    safe=$(echo "$name" | tr '/.' '__')
    (
      cd "$BUILD/tools/clang/unittests" || exit 97
      ./AllClangUnitTests --gtest_filter="$filter" 2>&1
      echo "RC=$?"
    ) > "$OUT/repro-${n}-${safe}.log" 2>&1
    v=$(grep -qE '\[  PASSED  \]' "$OUT/repro-${n}-${safe}.log" && echo PASS || echo FAIL)
  else
    safe=$(echo "$name" | tr '/' '_')
    python3 "$SRC/llvm/utils/lit/lit.py" -v "$BUILD/tools/clang/test/$name" \
      > "$OUT/repro-${n}-${safe}.log" 2>&1
    v=$(grep -qE '^  Passed *: *1 ' "$OUT/repro-${n}-${safe}.log" && echo PASS || echo FAIL)
  fi
  printf '%s\t%s\t%s\n' "$full" "$v" "$OUT/repro-${n}-$(echo "$name" | tr '/.' '__').log" >> "$OUT/repro-summary.tsv"
  echo "[$n] $full -> $v"
done < "$OUT/fails.txt"

echo
echo "## 汇总"
awk -F'\t' '{c[$2]++} END {for (k in c) print k, c[k]}' "$OUT/repro-summary.tsv"
