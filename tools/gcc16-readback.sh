#!/bin/bash
# tools/gcc16-readback.sh — GCC 全量 DejaGnu 三套件的「收口读回」单一入口
#
# 为什么需要它：check-gcc-c / check-gcc-c++ 走 check-parallel-*，-j4 下 runtest 分成
# 4 个分片各自写 <suite>/{,1,2,3}/<suite>.sum；单读 <suite>/<suite>.sum 在运行中会
# 低估约 4 倍。合并（contrib/dg-extract-results.sh）把分片改名 *.sum.sep 后重写主
# .sum，因此「主 .sum + 分片 .sum」求和在任何时刻都不重复计数（*.sum.sep 不匹配
# <suite>[0-9]*/<suite>.sum 这个 glob）。
#
# 用法:
#   tools/gcc16-readback.sh <build-dir> [<evidence-out-dir>]
#   默认 build-dir=/mnt/sda1/gccdev/build
#   evidence-out-dir 给了就把同一份报告 tee 到 <dir>/gcc16-readback.<ts>.txt
#
# 报告内容:
#   1. unit 状态（systemd transient unit gopi-gcc16-check：ActiveState/MainPID/起跑时间/ControlGroup）
#   2. 每套件：分片逐个 PASS/FAIL + 主 .sum 与分片的求和口径 + official `# of` 各项 + log 末行
#   3. 收口闸门：调用 tools/sum-fail-triage.sh（不带 ALLOW_PARTIAL），exit 3 = 未收口
#   4. 已收口时：三数一致性（official `# of unexpected failures` == grep -c '^FAIL' == 归类表 FAIL 行数）
#
# 退出码: 0=三套件全部收口且三数一致；3=有套件未收口（这是正常的中途状态，不是错误）；
#         4=已收口但三数不一致（数据不可引用，必须查）
# 注意：退出码必须在主 shell 里累加 —— `{ ... } | tee` 会把整块丢进子 shell，子 shell 里的
# 赋值出不来。本脚本因此先把报告写临时文件，最后一次性输出。
set -u
B=${1:-/mnt/sda1/gccdev/build}
OUT=${2:-}
HERE=$(cd "$(dirname "$0")" && pwd)
TS=$(date '+%Y%m%d-%H%M%S')
REP=$(mktemp) || exit 2
trap 'rm -f "$REP"' EXIT
w() { printf '%s\n' "$*" >> "$REP"; }

suite_main()   { case "$1" in gcc) echo "$B/gcc/testsuite/gcc/gcc.sum";; g++) echo "$B/gcc/testsuite/g++/g++.sum";; stdc++) echo "$B/x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum";; esac; }
suite_log()    { case "$1" in gcc) echo "$B/gcc/testsuite/gcc/gcc.log";; g++) echo "$B/gcc/testsuite/g++/g++.log";; stdc++) echo "$B/x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.log";; esac; }
suite_shards() { case "$1" in gcc) echo "$B"/gcc/testsuite/gcc[0-9]*/gcc.sum;; g++) echo "$B"/gcc/testsuite/g++[0-9]*/g++.sum;; stdc++) echo;; esac; }

# official <sum> <kind> -> 官方行末列数字；缺失 ≡ 0（dejagnu 对计数为 0 的类别整行不写）
official() { local v; v=$(grep -m1 "^# of $2" "$1" 2>/dev/null | awk '{print $NF}'); echo "${v:-0}"; }

rc_overall=0; closed_all=1

w "### gcc16-readback  ts=$TS  build=$B"
w ""
w "## 1. unit 状态（脱离 session 的证据：ControlGroup 在 user@1000.service/app.slice）"
systemctl --user show gopi-gcc16-check \
  -p ActiveState -p SubState -p MainPID -p ExecMainStartTimestamp -p ControlGroup 2>/dev/null >> "$REP" \
  || w 'systemctl --user show gopi-gcc16-check: 无此 unit（可能已被 --collect 回收）'
w ""
w "## 2. 每套件双口径（official \`# of\` vs 正文 grep -c；-j4 分片求和）"

for s in gcc g++ stdc++; do
  m=$(suite_main "$s"); l=$(suite_log "$s")
  w ""
  w "### suite=$s"
  w "main_sum=$m"
  w "log=$l"
  if [ ! -f "$m" ]; then
    w "state=ABSENT（该套件尚未产出 .sum：未起跑，或还没开始写）"
    closed_all=0
    continue
  fi
  w "main_mtime=$(stat -c '%y' "$m" | cut -c1-19)  main_size=$(stat -c %s "$m")"
  w "shards（合并后改名 *.sum.sep，不匹配下面这个 glob，故不会重复计数）:"
  nsh=0
  for f in $(suite_shards "$s"); do
    [ -f "$f" ] || continue
    nsh=$((nsh+1))
    printf '  %-56s PASS=%-7s FAIL=%-4s mtime=%s\n' "${f#$B/}" \
      "$(grep -c '^PASS' "$f")" "$(grep -c '^FAIL' "$f")" "$(stat -c '%y' "$f" | cut -c1-19)" >> "$REP"
  done
  w "  shard_count=$nsh"
  tp=0; tf=0
  for f in "$m" $(suite_shards "$s"); do
    [ -f "$f" ] || continue
    tp=$((tp+$(grep -c '^PASS' "$f"))); tf=$((tf+$(grep -c '^FAIL' "$f")))
  done
  w "SUM over main+shards: PASS=$tp FAIL=$tf"
  o='official(main .sum only):'
  for k in 'expected passes' 'unexpected failures' 'unexpected successes' 'expected failures' 'unresolved testcases' 'unsupported tests'; do
    o="$o  $k=$(official "$m" "$k")"
  done
  w "$o"
  w "official_missing_summary=$( [ "$(grep -c '^# of' "$m")" = 0 ] && echo yes || echo no )  Test_run_by_lines=$(grep -c '^Test run by' "$m")"
  w "log_last_line=[$(tail -n 1 "$l" 2>/dev/null | cut -c1-80)]"
  w "--- sum-fail-triage.sh（不带 ALLOW_PARTIAL）"
  "$HERE/sum-fail-triage.sh" "$m" "$l" "$s" > /tmp/gcc16-triage.$s.txt 2>/tmp/gcc16-triage.$s.err
  trc=$?
  w "triage_exit=$trc  （0=已收口；3=未收口；2=文件缺失）"
  sed -n '1,8p' /tmp/gcc16-triage.$s.txt >> "$REP"
  [ -s /tmp/gcc16-triage.$s.err ] && sed -n '1,12p' /tmp/gcc16-triage.$s.err >> "$REP"
  if [ "$trc" = 0 ]; then
    off=$(official "$m" 'unexpected failures')
    rec=$(grep -c '^FAIL' "$m")
    # 归类表把 FAIL / XPASS / UNRESOLVED 三种判定行都列出（XPASS 进 `# of unexpected successes`），
    # 所以「表行数」必须过滤到第 4 列以 FAIL: 开头的行：直接数表行数会把 XPASS 混进 FAIL 口径
    # （实测 14.4.0 gcc：91 FAIL + 17 XPASS = 108 行）。
    catrows=$(awk -F'\t' '$4 ~ /^FAIL:/ {n++} END{print n+0}' /tmp/gcc16-triage.$s.txt)
    xprows=$(awk -F'\t' '$4 ~ /^XPASS:/ {n++} END{print n+0}' /tmp/gcc16-triage.$s.txt)
    w "三数: official_unexpected_failures=$off  grep_c_FAIL=$rec  triage_FAIL_rows=$catrows （另有 XPASS 行 $xprows，不入 FAIL 口径）"
    if [ "$off" = "$rec" ] && [ "$rec" = "$catrows" ]; then
      w "三数一致=YES"
    else
      w "三数一致=NO（数据不可引用，需查）"; rc_overall=4
    fi
    # 类别合计（只对已收口可引用）
    awk -F'\t' '$4 ~ /^(FAIL|UNRESOLVED|XPASS):/ {c[$1]++} END {for (k in c) printf "  %-26s %d\n", k, c[k]}' \
      /tmp/gcc16-triage.$s.txt | sort -k2,2nr >> "$REP"
  else
    closed_all=0
  fi
done

w ""
if [ "$closed_all" = 1 ] && [ "$rc_overall" = 0 ]; then
  w "### 结论：三套件全部收口（triage exit 0）且三数一致"
else
  w "### 结论：至少一套件未收口 —— 只可引用上面列出的实测原始输出，禁止引用任何 PASS/FAIL 总数"
fi

if [ -n "$OUT" ]; then tee "$OUT/gcc16-readback.$TS.txt" < "$REP"; else cat "$REP"; fi

[ "$rc_overall" = 0 ] || exit "$rc_overall"
[ "$closed_all" = 1 ] || exit 3
exit 0
