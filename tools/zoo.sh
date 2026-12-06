#!/bin/bash
# tools/zoo.sh — 本机「一段 C++ 代码 × 全部编译器版本」godbolt 式矩阵 runner
#
# 这是 tools/matrix.sh 的扩展版（同一条 runner 血脉，不并排写第二套）：
#   保留 matrix.sh 的硬约束：
#     1. 退出码必须直取：`"$bin" ... >"$diag" 2>&1; rc=$?`，绝不经过管道/$(...)。
#     2. 诊断原文整段落文件（每个 (case,compiler) 一份 *.diag），不 head、不 grep、不截断。
#     3. LD_LIBRARY_PATH 只注入编译器子进程（env -u LD_LIBRARY_PATH + 具名变量），
#        绝不污染 runner 自身；gcc16 源码构建的 lib64 由注册表声明。
#     4. 新增版本 = tools/compilers.tsv 加一行数据，不改本脚本任何代码。
#   新增：
#     - 结果分类而非 0/非0：ok / error / ICE / segv / abort / timeout /
#       unsupported-std / env-broken / not-ready
#     - 行=编译器、列=用例、格=类别的矩阵；多数投票自动标分歧
#     - --syntax-only / --full 两模式分别记录；--std / --timeout 可配
#     - --diff-baseline 只报与已存基线的变化（回归模式）
#
# 用法：
#   tools/zoo.sh [选项] [CASE...]
#   CASE 形式：<case-id>=<路径>  或  <路径>（case-id 取文件名去扩展名）
#   不给 CASE 时读 tools/matrix/cases.list（兼容 matrix.sh 的清单格式）。
#
# 选项：
#   --syntax-only          -fsyntax-only（默认）
#   --full                 -c 完整编译到对象文件
#   --std=c++NN            指定 -std（默认 c++20）
#   --timeout N            单格超时秒数（默认 60）
#   --compilers ID[,ID...] 只跑指定编译器
#   --out DIR              输出目录（默认 out/；原始产物不进 git）
#   --list                 列出注册表条目并退出
#   --baseline DIR         把本次结果写为基线到 DIR（回归基准）
#   --diff-baseline DIR    与 DIR 中基线比对，只报变化的格子（回归模式）
#   -h|--help              本帮助
#
# 退出码：0 正常（含回归模式：无变化）/ 2 用法或配置错误 / 3 用例缺失 /
#         4 有编译器 install 未就绪 / 5 回归模式检测到变化。
#   注意：上述退出码是 runner 自身的；每格的编译器 rc 单独记录在 matrix.tsv 与诊断里。

set -u
set -o pipefail

SELF_DIR=$(cd "$(dirname "$0")" && pwd)
REPO_DIR=$(cd "$SELF_DIR/.." && pwd)
REGISTRY="$SELF_DIR/compilers.tsv"
DEFAULT_CASES="$SELF_DIR/matrix/cases.list"

MODE=syntax-only
STD=c++20
TIMEOUT=60
OUT_DIR=""
ONLY=""
LIST=0
BASELINE_SET=""
DIFF_BASELINE=""
CASE_ARGS=()

usage() { sed -n '2,42p' "$0" | sed 's/^# \{0,1\}//'; exit 2; }

while [ $# -gt 0 ]; do
  case "$1" in
    --syntax-only) MODE=syntax-only; shift ;;
    --full) MODE=full; shift ;;
    --std=*) STD=${1#--std=}; shift ;;
    --timeout) TIMEOUT=${2:?--timeout 需要一个秒数}; shift 2 ;;
    --timeout=*) TIMEOUT=${1#--timeout=}; shift ;;
    --compilers) ONLY=${2:?--compilers 需要 ID 列表}; shift 2 ;;
    --compilers=*) ONLY=${1#--compilers=}; shift ;;
    --out) OUT_DIR=${2:?--out 需要目录}; shift 2 ;;
    --out=*) OUT_DIR=${1#--out=}; shift ;;
    --list) LIST=1; shift ;;
    --baseline) BASELINE_SET=${2:?--baseline 需要目录}; shift 2 ;;
    --baseline=*) BASELINE_SET=${1#--baseline=}; shift ;;
    --diff-baseline) DIFF_BASELINE=${2:?--diff-baseline 需要目录}; shift 2 ;;
    --diff-baseline=*) DIFF_BASELINE=${1#--diff-baseline=}; shift ;;
    -h|--help) usage ;;
    -*) echo "zoo: 未知选项 $1" >&2; usage ;;
    *) CASE_ARGS+=("$1"); shift ;;
  esac
done

case "$MODE" in syntax-only|full) ;; *) echo "zoo: 模式只能是 --syntax-only 或 --full" >&2; exit 2 ;; esac
case "$STD" in c++*) ;; *) echo "zoo: --std 需要 c++NN 形式，得到 '$STD'" >&2; exit 2 ;; esac
case "$TIMEOUT" in ''|*[!0-9]*) echo "zoo: --timeout 需要正整数" >&2; exit 2 ;; esac
[ -f "$REGISTRY" ] || { echo "zoo: 找不到注册表 $REGISTRY" >&2; exit 2; }

# ---------------------------------------------------------------- 注册表读取
# 列：name path triple default_std max_std cxx_frontend extra_env extra_flags std_accepted notes
# 空字段用 '-' 占位（避免 read 合并连续 TAB 导致字段左移）。
REG_LINES=$(awk -F'\t' '!/^#/ && $1!="name" && NF>=10 {print}' "$REGISTRY")

if [ "$LIST" -eq 1 ]; then
  printf '%-12s %-9s %-8s %-8s %-10s %s\n' ID CXX_FRONTEND DEFAULT_STD MAX_STD READY PATH
  awk -F'\t' '{printf "%-12s %-9s %-8s %-8s %-10s %s\n", $1, $6, $4, $5, (-x $2 ? "READY" : "MISSING"), $2}' <<< "$REG_LINES"
  exit 0
fi

selected() {
  [ -z "$ONLY" ] && return 0
  case ",$ONLY," in *",$1,"*) return 0 ;; *) return 1 ;; esac
}

# ---------------------------------------------------------------- 用例收集
CASE_IDS=(); CASE_PATHS=()
if [ "${#CASE_ARGS[@]}" -gt 0 ]; then
  for spec in "${CASE_ARGS[@]}"; do
    case "$spec" in
      *=*) id=${spec%%=*}; p=${spec#*=} ;;
      *) p=$spec; id=$(basename "$p"); id=${id%.*} ;;
    esac
    CASE_IDS+=("$id"); CASE_PATHS+=("$p")
  done
elif [ -f "$DEFAULT_CASES" ]; then
  while read -r id p; do
    case "$id" in ''|\#*) continue ;; esac
    CASE_IDS+=("$id"); CASE_PATHS+=("$p")
  done < <(grep -vE '^[[:space:]]*(#|$)' "$DEFAULT_CASES")
else
  echo "zoo: 没有用例（给 CASE 参数或建 $DEFAULT_CASES）" >&2; exit 2
fi
[ "${#CASE_IDS[@]}" -gt 0 ] || { echo "zoo: 用例清单为空" >&2; exit 2; }

# ---------------------------------------------------------------- 输出目录
if [ -z "$OUT_DIR" ]; then OUT_DIR="$REPO_DIR/out"; fi
mkdir -p "$OUT_DIR" || { echo "zoo: 无法创建 $OUT_DIR" >&2; exit 2; }
DIAG_DIR="$OUT_DIR/diag"
mkdir -p "$DIAG_DIR"
TSV="$OUT_DIR/matrix.tsv"
: > "$TSV"
SUMMARY="$OUT_DIR/summary.txt"

# ---------------------------------------------------------------- 分类
# stdin 省略；参数：rc diag_file std_accepted(逗号表，'-' 表示未知)
categorize() {
  local rc=$1 errf=$2 accepted=$3 cat
  # 顺序很关键：ICE 的 stderr 里也有普通 error 行，先判崩溃类。
  case $rc in
    0) cat=ok ;;
    124|137) cat=timeout ;;
    139) cat=ICE ;;
    134|136) cat=ICE ;;
    4) cat=ICE ;;
    *) cat=error ;;
  esac
  if [ "$cat" = error ] && [ -s "$errf" ]; then
    if grep -qE 'internal compiler error|PLEASE submit a bug report|Stack dump|Assertion .* failed|编译器内部错误' "$errf" 2>/dev/null; then
      cat=ICE
    elif grep -qE "unrecognized command-line option ['\"]?-std=|invalid value ['\"].*['\"] in ['\"]-std=" "$errf" 2>/dev/null; then
      cat=unsupported-std
    elif grep -qE "fatal error:.*file not found|cannot find -lstdc\+\+|No such file or directory.*(iostream|vector|string)" "$errf" 2>/dev/null; then
      cat=env-broken
    fi
  fi
  # 能力表兜底：若该 std 明确不在接受表，且结果是普通错误，则判 unsupported-std。
  if [ "$cat" = error ] && [ "$accepted" != - ] && [ -n "$accepted" ]; then
    case ",$accepted," in
      *",$STD,"*) ;;
      *) cat=unsupported-std ;;
    esac
  fi
  printf '%s' "$cat"
}

# ---------------------------------------------------------------- 主循环
echo "=== zoo run $(date -Is)"
echo "    repo      : $REPO_DIR"
echo "    registry  : $REGISTRY"
echo "    cases     : ${#CASE_IDS[@]}"
echo "    mode      : $MODE, std=$STD, timeout=${TIMEOUT}s"
echo "    output    : $OUT_DIR"
echo

printf 'case\tcompiler\trc\tcategory\n' | tee "$TSV" >/dev/null

missing=0; notready=0; NOTREADY_IDS=""
for i in "${!CASE_IDS[@]}"; do
  case_id=${CASE_IDS[$i]}; rel=${CASE_PATHS[$i]}
  case_abs="$rel"
  [ -f "$case_abs" ] || case_abs="$REPO_DIR/$rel"
  if [ ! -f "$case_abs" ]; then
    echo "zoo: 缺用例 $case_id -> $rel" >&2; missing=$((missing+1)); continue
  fi

  while IFS=$'\t' read -r cid bin triple defstd maxstd cxxfe envspec flags accepted notes; do
    [ -z "$cid" ] && continue
    selected "$cid" || continue

    if [ "$cxxfe" != present ]; then
      # 无 C++ 前端的条目不进矩阵（gcc7/9/12）；格子记 not-ready 行，不参与分歧投票。
      rc=-; cat=not-ready
      diag="$DIAG_DIR/${case_id}.${cid}.diag"
      printf 'cxx_frontend=absent (%s)\n' "$notes" > "$diag"
      printf '%s\t%s\t%s\t%s\n' "$case_id" "$cid" "$rc" "$cat" >> "$TSV"
      continue
    fi
    if [ ! -x "$bin" ]; then
      rc=-; cat=not-ready
      diag="$DIAG_DIR/${case_id}.${cid}.diag"
      printf 'compiler binary missing: %s\n%s\n' "$bin" "$notes" > "$diag"
      case " $NOTREADY_IDS " in *" $cid "*) ;; *)
        echo "zoo: [未就绪] $cid 二进制不存在：$bin" >&2
        NOTREADY_IDS="$NOTREADY_IDS $cid"; notready=$((notready+1)) ;;
      esac
      printf '%s\t%s\t%s\t%s\n' "$case_id" "$cid" "$rc" "$cat" >> "$TSV"
      continue
    fi

    diag="$DIAG_DIR/${case_id}.${cid}.diag"
    objf="$OUT_DIR/${case_id}.${cid}.o"

    # env：清掉外部 LD_LIBRARY_PATH，仅叠加注册表声明的变量（逗号分隔 VAR=value）
    local_env=()
    [ "$envspec" != - ] && IFS=',' read -ra local_env <<< "$envspec" || local_env=()
    local_flags=()
    [ "$flags" != - ] && read -ra local_flags <<< "$flags" || local_flags=()

    if [ "$MODE" = full ]; then
      compile_args=(-std="$STD" -c "$case_abs" -o "$objf")
    else
      compile_args=(-std="$STD" -fsyntax-only "$case_abs")
    fi

    # ==== 关键：退出码直取，不经任何管道、不进 $(...) ====
    # 注：崩溃格（rc=139/134）时 bash 可能在 stderr 打印一行
    #     "Segmentation fault (core dumped)" job 通知——那是 shell 行为，
    #     不是编译器诊断，也不影响 rc 直取；编译器诊断已全部落 "$diag"。
    timeout --signal=KILL "$TIMEOUT" \
      env -u LD_LIBRARY_PATH "${local_env[@]}" \
      "$bin" "${compile_args[@]}" "${local_flags[@]}" \
      > "$diag" 2>&1
    rc=$?
    # ======================================================

    cat=$(categorize "$rc" "$diag" "$accepted")
    printf '%s\t%s\t%s\t%s\n' "$case_id" "$cid" "$rc" "$cat" >> "$TSV"
  done <<< "$REG_LINES"
done

# ---------------------------------------------------------------- 分歧判定
# 对同一 case，取参与投票的 category（排除 ok? 不排除：ok 也是多数派一种；
# 但排除 not-ready / unsupported-std / env-broken —— 它们表示"没覆盖/环境坏"，不是"不同意"）。
DISAGREE_TSV="$OUT_DIR/disagreements.tsv"
: > "$DISAGREE_TSV"
DISAGREE_COUNT=0
DISAGREE_LINE=""

build_matrix() {
  # 输出：第一行表头 case + 编译器列；其后每行 case 的各格（格内为 category，带 * 表示分歧）
  awk -F'\t' '
    NR==1 { next }
    {
      cases[$1]=1; comps[$2]=1; key=$1 SUBSEP $2
      cat[key]=$4; rc[key]=$3
      if ($4!="not-ready" && $4!="unsupported-std" && $4!="env-broken") tally[$1 SUBSEP $4]++
    }
    END {
      # 找每 case 的多数派 category
      for (c in cases) {
        best=""; bestn=0
        for (k in tally) {
          split(k,p,SUBSEP)
          if (p[1]!=c) continue
          if (tally[k]>bestn || (tally[k]==bestn && p[2]<best)) { best=p[2]; bestn=tally[k] }
        }
        majority[c]=best
      }
      # 表头
      n=0; for (x in comps) col[++n]=x
      for (i=1;i<=n;i++) for (j=i+1;j<=n;j++) if (col[i]>col[j]) {t=col[i];col[i]=col[j];col[j]=t}
      printf "case"
      for (i=1;i<=n;i++) printf "\t%s",col[i]
      printf "\n"
      # 行
      m=0; for (x in cases) row[++m]=x
      for (i=1;i<=m;i++) for (j=i+1;j<=m;j++) if (row[i]>row[j]) {t=row[i];row[i]=row[j];row[j]=t}
      for (i=1;i<=m;i++) {
        c=row[i]; printf "%s",c
        for (j=1;j<=n;j++) {
          k=c SUBSEP col[j]; v=cat[k]
          if (v=="") {printf "\t-"; continue}
          mark=""
          if (v!="not-ready" && v!="unsupported-std" && v!="env-broken" && majority[c]!="" && v!=majority[c]) mark="*"
          printf "\t%s%s",v,mark
        }
        printf "\n"
      }
      # 分歧明细
      for (i=1;i<=m;i++) {
        c=row[i]
        for (j=1;j<=n;j++) {
          k=c SUBSEP col[j]; v=cat[k]
          if (v=="" || v=="not-ready" || v=="unsupported-std" || v=="env-broken") continue
          if (majority[c]!="" && v!=majority[c])
            printf "DISAGREE\t%s\t%s\t%s\t%s\t%s\n", c, col[j], v, majority[c], rc[k]
        }
      }
    }
  ' "$TSV"
}

MATRIX_OUT="$OUT_DIR/matrix.txt"
build_matrix > "$MATRIX_OUT"
awk -F'\t' '$1=="DISAGREE" {print}' "$MATRIX_OUT" > "$DISAGREE_TSV"
DISAGREE_COUNT=$(wc -l < "$DISAGREE_TSV")

echo "=== 矩阵（行=编译器列展示；列为用例；格=category，* = 与多数派分歧）"
cat "$MATRIX_OUT" | head -n -"$DISAGREE_COUNT" 2>/dev/null || sed "/^DISAGREE/d" "$MATRIX_OUT"
echo
if [ "$DISAGREE_COUNT" -gt 0 ]; then
  echo "=== $DISAGREE_COUNT 个分歧（自动标出）"
  cat "$DISAGREE_TSV"
else
  echo "=== 0 个分歧"
fi
echo
echo "=== 诊断原文：$DIAG_DIR （每格一份 *.diag，未截断）"
echo "=== TSV：$TSV  摘要：$SUMMARY"

# 摘要文件（单行总结 + 分类计数）
{
  echo "zoo summary $(date -Is) mode=$MODE std=$STD timeout=${TIMEOUT}s"
  echo "disagreements=$DISAGREE_COUNT"
  awk -F'\t' 'NR>1 {c[$4]++} END {for (k in c) printf "category=%s count=%d\n",k,c[k]}' "$TSV" | sort
} > "$SUMMARY"

# ---------------------------------------------------------------- 基线模式
if [ -n "$BASELINE_SET" ]; then
  mkdir -p "$BASELINE_SET"
  cp "$TSV" "$BASELINE_SET/matrix.tsv"
  cp "$SUMMARY" "$BASELINE_SET/summary.txt"
  echo "=== 基线已写入 $BASELINE_SET"
fi

RESULT=0
if [ -n "$DIFF_BASELINE" ]; then
  BASE_TSV="$DIFF_BASELINE/matrix.tsv"
  if [ ! -f "$BASE_TSV" ]; then
    echo "zoo: 基线文件不存在 $BASE_TSV" >&2; exit 2
  fi
  DIFF_OUT="$OUT_DIR/diff.txt"
  # 逐格比对 (case,compiler) 的 (rc,category)；只输出变化
  awk -F'\t' '
    NR==FNR { if (FNR>1) base[$1 SUBSEP $2]=$3"/"$4; next }
    FNR>1 {
      k=$1 SUBSEP $2; cur=$3"/"$4
      if (!(k in base)) printf "ADDED\t%s\t%s\t%s\n",$1,$2,cur
      else if (base[k]!=cur) printf "CHANGED\t%s\t%s\t%s\t->\t%s\n",$1,$2,base[k],cur
      seen[k]=1
    }
    END { for (k in base) if (!(k in seen)) { split(k,p,SUBSEP); printf "REMOVED\t%s\t%s\t%s\n",p[1],p[2],base[k] } }
  ' "$BASE_TSV" "$TSV" | sort > "$DIFF_OUT"
  n=$(wc -l < "$DIFF_OUT")
  echo "=== 回归比对：$DIFF_BASELINE/matrix.tsv"
  if [ "$n" -eq 0 ]; then
    echo "=== 0 个变化（与基线一致）"
  else
    echo "=== $n 个变化"
    cat "$DIFF_OUT"
    RESULT=5
  fi
  echo "=== 变化明细：$DIFF_OUT"
fi

if [ "$missing" -gt 0 ]; then echo "zoo: $missing 个用例缺失" >&2; exit 3; fi
if [ "$notready" -gt 0 ]; then echo "zoo: $notready 个编译器未就绪（格子记 not-ready，不参与投票）" >&2; exit 4; fi
exit "$RESULT"
