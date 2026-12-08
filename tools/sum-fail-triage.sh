#!/bin/bash
# tools/sum-fail-triage.sh — 把一份「已收口」的 DejaGnu .sum 的每个 FAIL 归类，并回 .log 取证据行号
#
# 为什么必须等收口：并行 runtest 分片（gcc/gcc1/gcc2/gcc3）合并时，make 先把分片
# *.sum 改名 *.sum.sep，再用 contrib/dg-extract-results.sh 重写成单份 gcc.sum，
# **.log 同样被重写**——分片阶段的行号在合并后全部失效。本工具因此拒绝未收口的 .sum。
#
# 用法:
#   tools/sum-fail-triage.sh <sum> <log> [<suite-label>]
#   环境变量 WIN=<n>  证据窗半径（默认 15 行）
#
# 输出:
#   1. 汇总：官方 `# of ...` 行 与 正文逐行 grep 复算 并列（不一致 = 数据不可用）
#   2. 每个 FAIL/UNRESOLVED/XPASS 一行：类别、.sum 行号、.log 行号、证据原文
#   3. 类别合计 + 真实语义回归计数
#
# 类别判据（每条都要求 .log 证据，不允许"看名字猜"）:
#   xpass-expected-success  .sum 判定为 XPASS —— 意外成功，不是失败
#   guality-optimized-out   .log 证据窗内出现 '<optimized out>'（GDB 看不到被优化掉的变量）
#   timeout-killed          .log 证据窗内出现 'WARNING: program timed out'（.sum 常只写
#                           'exit status is 1' 且 Excess errors 为空 —— 不重跑取证就会误判成语义回归）
#   excess-errors-diag      .log 证据窗内出现 error:/Error N/internal compiler error/segmentation fault
#   guality-value-mismatch  判定行前一行是 "<实际值> != <期望值>"（guality.h 的值不匹配）
#   no-evidence             .log 里找不到以上任何信号，或该用例在 .log 里根本没有判定行
#                           —— 必须显式暴露，不许塞进别类
set -u
sum=${1:?usage: sum-fail-triage.sh <sum> <log> [label]}
log=${2:?usage: sum-fail-triage.sh <sum> <log> [label]}
label=${3:-$(basename "$(dirname "$sum")")}
WIN=${WIN:-15}

[ -f "$sum" ] || { echo "FATAL: no such .sum: $sum" >&2; exit 2; }
[ -f "$log" ] || { echo "FATAL: no such .log: $log" >&2; exit 2; }
if ! grep -q '^# of unexpected failures' "$sum"; then
  echo "FATAL: $sum 没有 '# of unexpected failures' 汇总行 —— 这是未收口的并行分片，合并时行号会全部失效，不可引用" >&2
  exit 3
fi

echo "### suite=$label"
echo "### sum=$sum"
echo "### log=$log"
echo "### win=$WIN"
echo
echo '## 1. 汇总：官方行 vs 正文复算'
for k in 'expected passes' 'unexpected failures' 'unexpected successes' \
         'expected failures' 'unresolved testcases' 'unsupported tests'; do
  v=$(grep -m1 "^# of $k" "$sum" | awk '{print $NF}')
  printf 'official  %-24s %s\n' "# of $k" "${v:-<ABSENT>}"
done
printf 'recount   %-24s %s\n' '^PASS'       "$(grep -c '^PASS' "$sum")"
printf 'recount   %-24s %s\n' '^FAIL'       "$(grep -c '^FAIL' "$sum")"
printf 'recount   %-24s %s\n' '^UNRESOLVED' "$(grep -c '^UNRESOLVED' "$sum")"
printf 'recount   %-24s %s\n' '^XPASS'      "$(grep -c '^XPASS' "$sum")"
printf 'recount   %-24s %s\n' '^XFAIL'      "$(grep -c '^XFAIL' "$sum")"
echo

# .sum 判定行 → 待查表（sumline TAB kind TAB text）
tbl=$(mktemp); want=$(mktemp); trap 'rm -f "$tbl" "$want"' EXIT
grep -nE '^(FAIL|UNRESOLVED|XPASS):' "$sum" | awk -F: '{
  sl=$1; rest=substr($0, index($0,":")+1); sub(/^ /,"",rest);
  k=rest; sub(/:.*/,"",k);
  print sl "\t" k "\t" rest
}' > "$tbl"
cut -f3 "$tbl" | sed -e 's/^[A-Z]*: //' | sort -u > "$want"

# 单次顺序扫 .log：记录判定行锚点 + 三类证据 marker 的行号与原文
awk -F'\t' -v win="$WIN" -v wantf="$want" -v rowsf="$tbl" '
  BEGIN {
    while ((getline l < wantf) > 0) W[l] = 1
    close(wantf)
    nO=0; nT=0; nE=0; prev=""
  }
  {
    line = $0
    # 判定行锚点：FAIL:/UNRESOLVED:/XPASS: 后的文本逐字匹配 .sum
    if (line ~ /^(FAIL|UNRESOLVED|XPASS): /) {
      t = line; sub(/^(FAIL|UNRESOLVED|XPASS): /, "", t)
      if (t in W && !(t in A)) { A[t] = NR; PREV[NR] = prev }
    }
    if (line ~ /[^ \t]/) prev = line
    if (index(line, "<optimized out>") > 0)  { O[++nO] = NR; T[NR] = line }
    if (index(line, "WARNING: program timed out") > 0) { P[++nP] = NR; T2[NR] = line }
    if (line ~ /error:|Error [0-9]|internal compiler error|segmentation fault/) { E[++nE] = NR; T3[NR] = line }
  }
  function near(arr, n, a,   i, best) {
    best = 0
    for (i = 1; i <= n; i++) if (arr[i] >= a - win && arr[i] <= a + win) best = arr[i]
    return best
  }
  END {
    while ((getline r < rowsf) > 0) {
      split(r, f, "\t"); sl = f[1]; kind = f[2]; t = f[3]
      key = t; sub(/^(FAIL|UNRESOLVED|XPASS): /, "", key)   # .sum 判定行 → 用例文本（.log 里逐字出现）
      cat = "no-evidence"; lg = 0; ev = ""
      if (kind == "XPASS") {
        cat = "xpass-expected-success"; lg = (key in A) ? A[key] : 0
        ev = "XPASS: 预期失败却通过（意外成功），不是失败"
      } else if (key in A) {
        a = A[key]
        o = near(O, nO, a); p = near(P, nP, a); e = near(E, nE, a)
        if (o)      { cat = "guality-optimized-out"; lg = o; ev = T[o] }
        else if (p) { cat = "timeout-killed";        lg = p; ev = T2[p] }
        else if (e) { cat = "excess-errors-diag";    lg = e; ev = T3[e] }
        else if (PREV[a] ~ / != /) {
          # guality.h 在判定行前一行打印 "<实际值> != <期望值>"：值不匹配，不是冰法/诊断类
          cat = "guality-value-mismatch"; lg = a - 1; ev = PREV[a]
        }
        else if (PREV[a] ~ /failed in|short test summary info/) {
          cat = "pytest-harness-fail"; lg = a - 1; ev = PREV[a]
        }
        else        { lg = a; ev = "(.log 锚点行无上述信号)" }
      }
      ev2 = ev; gsub(/\t/, " ", ev2)
      if (length(ev2) > 150) ev2 = substr(ev2, 1, 150)
      printf "%s\t%s\t%s\t%s\t%s\n", cat, sl, lg, t, ev2
    }
  }
' "$log" > "$tbl.rows"

echo '## 2. 逐条归类'
printf '%s\t%s\t%s\t%s\t%s\n' 'CATEGORY' 'SUM-LINE' 'LOG-LINE' 'TESTNAME' 'EVIDENCE'
cat "$tbl.rows"
echo
echo '## 3. 类别合计'
awk -F'\t' '{c[$1]++} END {for (k in c) printf "%6d  %s\n", c[k], k}' "$tbl.rows" | sort -k1,1nr
echo
awk -F'\t' '$1=="no-evidence"{n++} $1=="excess-errors-diag"{m++} END {
  printf "真实语义回归（可疑：既非 XPASS、也非 GDB/编排器证据类）= %d（其中 excess-errors-diag %d / no-evidence %d）\n", n+m, m+0, n+0
}' "$tbl.rows"
