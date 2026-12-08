#!/bin/bash
# tools/sum-fail-triage.sh — 把一份「已收口」的 DejaGnu .sum 的每个 FAIL 归类，并回 .log 取证据行号
#
# 为什么必须等收口：并行 runtest 分片（gcc/gcc1/gcc2/gcc3）合并时，make 先把分片
# *.sum 改名 *.sum.sep，再用 contrib/dg-extract-results.sh 重写成单份 gcc.sum，
# **.log 同样被重写**——分片阶段的行号在合并后全部失效。本工具因此拒绝未收口的 .sum。
#
# 【收口判据（2026-12-09 纠正）】
# 旧判据「.sum 是否含 `# of unexpected failures`」是错的：DejaGnu 的
# /usr/share/dejagnu/framework.exp（1.6.2，proc log_summary 起于 :391）在输出循环
# :448-464 里对每个计数类写行前都有 `if { $val > 0 }` 守卫 —— **计数为 0 的类别整行不写**。
# 于是一份已收口、零 FAIL 的 .sum 永远没有 `# of unexpected failures` 行
# （实测 14.4.0 libstdc++：已收口，`# of` 只有 3 行：19562/127/385，FAIL=0）。
# 用旧判据会把**零失败**的完整结果永久判成「未收口」，这正是本工具要修掉的假阴性。
#
# 现值判据（全部必需，全部可脚本化）:
#   C1  .log 最后一行匹配 ^runtest completed at   ← runtest 正常退出的唯一硬标记
#   C2  .sum 与 .log 都含 '=== <tool> Summary ==='，且 .sum 至少一行 ^# of
#   C3  .sum 里 ^Test run by 恰好 1 行（>1 = 同一份文件被重启追加，不是单次全量）；
#       且没有被更新的分片盖过去：.sum 所在目录及其一级子目录下不存在 mtime 晚于
#       .sum 的 *.sum.sep
#       ※ 注意：**.sum.sep 存在本身不是未收口证据** —— 合并成功后分片文件作为残留留在
#         盘上（实测 14.4.0 与 15.3.0 的 gcc.sum / libstdc++.sum 收口后都仍各有 4 个
#         *.sum.sep，且每个 *.sum.sep 自己也带 1 行 Test run by 与完整 `# of` 块）。
#         只有「分片比 .sum 新」才说明合并还没发生。判据必须用 mtime 排序，不能用存在性。
#   C4  .sum mtime 静置 ≥CLOSED_SETTLE 秒（默认 10）不变 —— 证明没有进程还在写它；
#       若 .sum 的 mtime 早已比 CLOSED_SETTLE 更旧（正常的历史结果），单次 stat 即为等价证据，
#       不再空等（14.4.0 libstdc++ 收口 mtime 2026-12-09 04:32，跑一次不等）。
#
# 用法:
#   tools/sum-fail-triage.sh <sum> <log> [<suite-label>]
#   tools/sum-fail-triage.sh --self-test        # 收口闸门的回归自测（3-4 例，约 10-20 秒）
#   环境变量 WIN=<n>            证据窗半径（默认 15 行）
#   环境变量 CLOSED_SETTLE=<n>  C4 的静置秒数（默认 10）
#   环境变量 ALLOW_PARTIAL=1    允许对未收口的并行分片跑（只取类别，行号不可引用）
#                               —— 类别判据是「.log 里的内容」，内容在合并后不变，
#                                  所以类别可以提前得出；行号会被 dg-extract-results.sh
#                                  重写，绝不能引用。默认关闭（未收口 → exit 3）。
#
# 退出码: 0=已收口并出表；2=文件缺失；3=.sum 未收口（且未置 ALLOW_PARTIAL=1）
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
WIN=${WIN:-15}
CLOSED_SETTLE=${CLOSED_SETTLE:-10}
ALLOW_PARTIAL=${ALLOW_PARTIAL:-0}

# ---------------------------------------------------------------- 收口判据 C1..C4
CLOSED_REASONS=()

_nc() { CLOSED_REASONS+=("$1"); return 1; }

# is_closed <sum> <log> -> 0=已收口，1=未收口（理由写进 CLOSED_REASONS）
is_closed() {
  local s=$1 l=$2 last n sdir newer m0 now m1
  CLOSED_REASONS=()
  [ -f "$s" ] || { _nc "C0 .sum 不存在: $s"; return 1; }
  [ -f "$l" ] || { _nc "C0 .log 不存在: $l"; return 1; }
  case "$s" in
    *.sum.sep) _nc "C0 传入的是未合并的分片文件（*.sum.sep），不是 dg-extract-results.sh 合并后的单份 .sum"; return 1 ;;
  esac

  # C1
  last=$(tail -n 1 "$l" 2>/dev/null)
  case "$last" in
    "runtest completed at "*) ;;
    *) _nc "C1 .log 末行不是 'runtest completed at <date>'（实得: ${last:0:70}）"; return 1 ;;
  esac

  # C2
  grep -qE '^[[:space:]]*=== .* Summary ===' "$s" \
    || { _nc "C2 .sum 无 '=== <tool> Summary ===' 头行"; return 1; }
  grep -qE '^[[:space:]]*=== .* Summary ===' "$l" \
    || { _nc "C2 .log 无 '=== <tool> Summary ===' 头行"; return 1; }
  grep -q '^# of' "$s" \
    || { _nc "C2 .sum 无任何 '# of' 汇总行"; return 1; }

  # C3-a: 单次全量的 Test run by 头行
  n=$(grep -c '^Test run by' "$s")
  [ "$n" = 1 ] || { _nc "C3 .sum 的 'Test run by' 行数=$n（应为 1 = 一次全量）"; return 1; }
  # C3-b: 分片是否比 .sum 更新（存在性不算，见文件头说明）
  sdir=$(dirname "$s")
  newer=$(find "$sdir" -maxdepth 2 -name '*.sum.sep' -newer "$s" 2>/dev/null | head -5 | tr '\n' ' ')
  [ -z "$newer" ] || { _nc "C3 有比分片更新于 .sum 的分片文件（合并尚未发生）: ${newer% }"; return 1; }

  # C4: mtime 静置
  m0=$(stat -c %Y "$s")
  now=$(date +%s)
  if [ $((now - m0)) -lt "$CLOSED_SETTLE" ]; then
    sleep "$CLOSED_SETTLE"
    m1=$(stat -c %Y "$s")
    [ "$m1" = "$m0" ] || { _nc "C4 .sum mtime 在 ${CLOSED_SETTLE}s 内发生变化（仍有进程在写）"; return 1; }
  fi
  return 0
}

# ---------------------------------------------------------------- 回归自测
# 用例: ①真实已收口 .sum（零 FAIL、无 'unexpected failures' 行）必 exit 0
#       ②截断/未收口 .sum 必 exit 3
#       ③分片残留但分片比 .sum 新（合并未发生）必 exit 3
#       ④最小合成已收口件必 exit 0（不依赖构建树存在）
self_test() {
  local me=$0 tmp real_sum pass=0 fail=0
  tmp=$(mktemp -d) || { echo "FATAL: mktemp 失败" >&2; return 2; }
  real_sum=${REAL_SUM:-/mnt/sda1/gccdev/gccs-build/14.4.0/x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum}

  _mk_closed() { # $1=dir 造一份最小可收口 .sum/.log
    mkdir -p "$1"
    {
      echo "Test run by nick on $(date)"
      printf '\t\t=== gcc Summary ===\n\n'
      printf '# of expected passes\t\t2\n'
      printf '# of unsupported tests\t\t1\n\n'
      echo "/x/xgcc  version 14.4.0 (GCC) "
    } > "$1/x.sum"
    {
      echo "Test run by nick on $(date)"
      echo "PASS: smoke-1"
      printf '\t\t=== gcc Summary ===\n\n'
      printf '# of expected passes\t\t2\n\n'
      echo "runtest completed at $(date)"
    } > "$1/x.log"
  }

  _case() { # $1=描述 $2=期望 rc $3=sum $4=log
    local d=$1 want=$2 s=$3 l=$4 got
    "$me" "$s" "$l" selftest >/dev/null 2>&1; got=$?
    if [ "$got" = "$want" ]; then
      echo "ok   [$d] exit=$got (期望 $want)"; pass=$((pass+1))
    else
      echo "FAIL [$d] exit=$got (期望 $want)"; fail=$((fail+1))
    fi
  }

  echo '### 自测: 收口闸门回归用例'

  # ④ 最小合成已收口件（先做，mtime 新 → 会真正走 C4 的 10s 静置）
  _mk_closed "$tmp/closed"
  _case '最小合成已收口件' 0 "$tmp/closed/x.sum" "$tmp/closed/x.log"

  # ① 真实零 FAIL 已收口 .sum：旧判据必误判未收口，新判据必 exit 0
  if [ -f "$real_sum" ] && [ -f "${real_sum%.sum}.log" ]; then
    if grep -q '^# of unexpected failures' "$real_sum"; then
      echo "SKIP [真实 14.4.0 libstdc++ .sum] 该文件含 '# of unexpected failures'，不是本用例要的零 FAIL 样本"
    else
      _case '真实 14.4.0 libstdc++ 已收口 .sum（零 FAIL，无 unexpected failures 行）' 0 \
        "$real_sum" "${real_sum%.sum}.log"
    fi
  else
    echo "SKIP [真实 14.4.0 libstdc++ .sum] 构建树不在本机: $real_sum"
  fi

  # ② 截断：.sum 只到正文（无 Summary 尾块）、.log 无 runtest completed —— 被 kill 的半截态
  mkdir -p "$tmp/trunc"
  grep -v -e '^# of' -e 'Summary ===' -e '^/x/xgcc' "$tmp/closed/x.sum" > "$tmp/trunc/x.sum"
  grep -v -e '^# of' -e 'Summary ===' -e '^runtest completed at ' "$tmp/closed/x.log" > "$tmp/trunc/x.log"
  _case '截断态（.log 无 runtest completed / .sum 无 Summary+# of）' 3 "$tmp/trunc/x.sum" "$tmp/trunc/x.log"

  # ③ 分片残留且分片比 .sum 新（= 合并尚未发生）。时间戳钉死，不依赖 cp/touch 的时钟抖动。
  mkdir -p "$tmp/shard/x1"
  cp "$tmp/closed/x.sum" "$tmp/shard/x.sum"
  cp "$tmp/closed/x.log" "$tmp/shard/x.log"
  cp "$tmp/closed/x.sum" "$tmp/shard/x1/x.sum.sep"
  touch -d '2026-01-02 00:00:00' "$tmp/shard/x.sum"
  touch -d '2026-01-03 00:00:00' "$tmp/shard/x1/x.sum.sep"
  _case '分片比 .sum 新（合并未发生）' 3 "$tmp/shard/x.sum" "$tmp/shard/x.log"

  # ③' 反向保证：分片比 .sum 旧（= 合并完成后的残留，**真实现场就是这样**）不得误判
  mkdir -p "$tmp/resid/x1"
  cp "$tmp/closed/x.sum" "$tmp/resid/x.sum"
  cp "$tmp/closed/x.log" "$tmp/resid/x.log"
  cp "$tmp/closed/x.sum" "$tmp/resid/x1/x.sum.sep"
  touch -d '2026-01-03 00:00:00' "$tmp/resid/x.sum"
  touch -d '2026-01-02 00:00:00' "$tmp/resid/x1/x.sum.sep"
  _case '分片比 .sum 旧（合并完成后的残留）不得误判' 0 "$tmp/resid/x.sum" "$tmp/resid/x.log"

  # ③'' 分片文件自身被当参数传入（*.sum.sep 带完整 # of 块与 Test run by，最像"已收口"）
  _case '直接传分片文件 *.sum.sep' 3 "$tmp/resid/x1/x.sum.sep" "$tmp/resid/x.log"

  rm -rf "$tmp"
  echo "### 自测: pass=$pass fail=$fail"
  [ "$fail" = 0 ] || return 1
  return 0
}

if [ "${1:-}" = --self-test ]; then shift; self_test; exit $?; fi

sum=${1:?usage: sum-fail-triage.sh <sum> <log> [label]  |  --self-test}
log=${2:?usage: sum-fail-triage.sh <sum> <log> [label]}
label=${3:-$(basename "$(dirname "$sum")")}

[ -f "$sum" ] || { echo "FATAL: no such .sum: $sum" >&2; exit 2; }
[ -f "$log" ] || { echo "FATAL: no such .log: $log" >&2; exit 2; }

if is_closed "$sum" "$log"; then
  echo "### closed=1（C1 runtest completed / C2 Summary+ # of / C3 单次全量且无更新分片 / C4 mtime 静置）"
else
  {
    echo "WARNING: $sum 未收口，判据明细:"
    printf 'WARNING:   - %s\n' "${CLOSED_REASONS[@]}"
  } >&2
  if [ "$ALLOW_PARTIAL" = 1 ]; then
    echo "WARNING: ALLOW_PARTIAL=1 —— 只取 CATEGORY，LOG-LINE / SUM-LINE 在合并后全部失效，禁止引用。" >&2
  else
    echo "FATAL: $sum 未收口（见上列判据）。未收口的 .sum 在合并时行号会全部失效，不可引用；确需只取类别请传 ALLOW_PARTIAL=1" >&2
    exit 3
  fi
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
printf 'recount   %-24s %s\n' '^UNSUPPORTED' "$(grep -c '^UNSUPPORTED' "$sum")"

# 官方行 vs 复算一致性：官方行缺失（零则该类整行不写）等价于该类计数 0
mism=0
_pair() { # $1=复算数 $2=官方类别名
  local rc=$1 off
  off=$(grep -m1 "^# of $2" "$sum" | awk '{print $NF}'); off=${off:-0}
  if [ "$rc" != "$off" ]; then
    printf 'MISMATCH  %-24s official=%s recount=%s\n' "# of $2" "$off" "$rc"; mism=$((mism+1))
  fi
}
_pair "$(grep -c '^PASS' "$sum")"        'expected passes'
_pair "$(grep -c '^FAIL' "$sum")"        'unexpected failures'
_pair "$(grep -c '^XPASS' "$sum")"       'unexpected successes'
_pair "$(grep -c '^XFAIL' "$sum")"       'expected failures'
_pair "$(grep -c '^UNRESOLVED' "$sum")"  'unresolved testcases'
_pair "$(grep -c '^UNSUPPORTED' "$sum")" 'unsupported tests'
[ "$mism" = 0 ] && echo 'consistency: 六类官方计数 = 正文复算（官方未写行 ≡ 该类为 0）' \
                || echo "consistency: $mism 类不一致 —— 该 .sum 的计数不可引用"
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
    nO=0; nT=0; nE=0; prevline=""
  }
  {
    line = $0
    # 判定行锚点：FAIL:/UNRESOLVED:/XPASS: 后的文本逐字匹配 .sum
    if (line ~ /^(FAIL|UNRESOLVED|XPASS): /) {
      t = line; sub(/^(FAIL|UNRESOLVED|XPASS): /, "", t)
      if (t in W && !(t in A)) { A[t] = NR; PREV[NR] = prevline }
    }
    prevline = line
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
        # 判据优先级：
        #   1) 判定行紧邻的上一行是 "<值> != <期望>" 且不是 <optimized out> → 值不匹配
        #   2) 否则取窗口内**最近**的 marker（不搞固定优先级：窗口 ±WIN 行，固定优先级会
        #      让 20 行外属于别的用例的 marker 抢走归类）；距离相同按 optimized-out > diag > timeout
        #   3) 再否则 pytest 编排器失败
        #   4) 都没有 → no-evidence（显式暴露，不许塞进别类）
        if (PREV[a] ~ / != / && PREV[a] !~ /<optimized out>/) {
          cat = "guality-value-mismatch"; lg = a - 1; ev = PREV[a]
        }
        else if (o || p || e) {
          # 距离必须取绝对值：marker 可能在判定行**之后**（如 "<optimized out> != N"
          # 就印在 FAIL 行下面一行），用有符号差会把 -1 当成最近而选错类。
          do_ = (o ? (a>o ? a-o : o-a) : 1e9)
          dp = (p ? (a>p ? a-p : p-a) : 1e9)
          de = (e ? (a>e ? a-e : e-a) : 1e9)
          if (do_ <= de && do_ <= dp) { cat = "guality-optimized-out"; lg = o; ev = T[o] }
          else if (de <= dp)          { cat = "excess-errors-diag";    lg = e; ev = T3[e] }
          else                        { cat = "timeout-killed";        lg = p; ev = T2[p] }
        }
        else if (PREV[a] ~ /failed in|short test summary info/) {
          cat = "pytest-harness-fail"; lg = a - 1; ev = PREV[a]
        }
        else { lg = a; ev = "(.log 锚点行无上述信号)" }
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
