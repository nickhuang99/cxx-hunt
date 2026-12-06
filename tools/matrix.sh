#!/bin/bash
# tools/matrix.sh — 用例 × 编译器 矩阵 runner（clang 多版本矩阵的底座）
#
# 设计约束（都是踩过的坑，见 devdoc/clang-matrix-recipe.md）：
#   1. 退出码必须直取：`"$compiler" ... >"$err" 2>&1; rc=$?` —— 不得经过任何管道，
#      否则 $? 取到的是管道最后一个命令（tee/head）的退出码，崩溃信号被吞掉。
#      同理：不得把编译器调用写进 $(...) 之后再取 $?。
#   2. 诊断原文整段落文件（一 (case,compiler) 一个文件），不 head、不 grep、
#      不截断 —— GCC 崩溃时的类型名可以长达数千字符，被截断就丢了根因。
#   3. gcc16 是源码构建在 /mnt/sda1（非系统 prefix），必须带 LD_LIBRARY_PATH。
#      这个环境变量属于编译器条目，不是全局设置，由 registry 声明。
#   4. clang 在本机找不到 libstdc++ 头文件（没有 gcc 安装的探测路径），
#      必须显式 -isystem；同样由 registry 声明。
#   5. 结果四元组 (case, compiler, rc, category)，category ∈ ok/error/ICE/segv/abort/timeout。
#      "非零退出码" 不是结论：1=正常拒绝，4/134/139=编译器自身崩溃，两者缺陷判定完全相反。
#
# 用法：
#   tools/matrix.sh                         # 默认：tools/matrix/cases.list × 默认三点
#   tools/matrix.sh -c cases.list           # 指定用例清单
#   tools/matrix.sh -m full                 # 完整编译（-c 到对象文件），默认 fsyntax
#   tools/matrix.sh -C gcc11,clang13        # 只跑指定编译器
#   tools/matrix.sh -t 60                   # 单次编译超时秒数（默认 60）
#   tools/matrix.sh -o /path/outdir         # 诊断落盘目录（默认 $GOPI_MATRIX_OUT 或 mktemp）
#   tools/matrix.sh -l                      # 列出注册的编译器并退出
#
# 退出码：0 = 矩阵跑完（无论各格 rc 为何）；2 = 用法/环境错误；3 = 有用例文件缺失；
#         4 = 有编译器 install 未就绪（注册表第 6 字段标了源码版本但二进制不存在）——
#             这是显式失败，不是静默跳过：格子留 '-'，并打印补齐命令。

set -u
set -o pipefail

SELF_DIR=$(cd "$(dirname "$0")" && pwd)
REPO_DIR=$(cd "$SELF_DIR/.." && pwd)

MODE=fsyntax
OUT_DIR=${GOPI_MATRIX_OUT:-}
TIMEOUT=60
CASES_FILE="$SELF_DIR/matrix/cases.list"
STD=c++20
ONLY=""

# ---------------------------------------------------------------- 编译器注册表
# 字段：id|显示名|二进制|额外环境|额外参数|源码版本
#   第 6 字段「源码版本」为空 = 系统/预装包（install 未就绪时只说路径不存在）；
#   非空 = 本矩阵从源码构建的版本号，install 未就绪时打印**显式报错**
#   并给出补齐命令 tools/clang-build.sh <版本>，绝不静默跳过（见 exit 4）。
# 新增版本只需加一行 —— 这是整个矩阵唯一需要改的地方。
REGISTRY=$(cat <<'EOF'
gcc11|g++-11 11.4.0|/usr/bin/g++-11|||
gcc16|g++ 16.2.0 (/mnt/sda1/gccdev)|/mnt/sda1/gccdev/install/bin/g++|LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64||
clang13|clang++ 13.0.1 (/mnt/sda1/gccdev/clangdev)|/mnt/sda1/gccdev/clangdev/install/clang-13/bin/clang++||-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11|
clang14|clang++ 14.0.6 (源码构建)|/mnt/sda1/gccdev/clangdev/install/clang-14.0.6/bin/clang++||-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11|14.0.6
clang15|clang++ 15.0.7 (源码构建)|/mnt/sda1/gccdev/clangdev/install/clang-15.0.7/bin/clang++||-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11|15.0.7
clang16|clang++ 16.0.6 (源码构建)|/mnt/sda1/gccdev/clangdev/install/clang-16.0.6/bin/clang++||-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11|16.0.6
clang17|clang++ 17.0.6 (源码构建)|/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang++||-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11|17.0.6
clang14-sys|clang++ 14.0.0 (系统包 /usr/local/bin)|/usr/local/bin/clang-14||-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11|
EOF
)
# 第 6 字段缺省时补空，统一成 6 列，下游 read 才不会把参数吃进错位字段
REGISTRY=$(echo "$REGISTRY" | awk -F'|' 'BEGIN{OFS="|"} {while (NF<6) $(NF+1)=""; print}')

usage() { sed -n '2,32p' "$0" | sed 's/^# \{0,1\}//'; exit 2; }

while getopts "c:m:C:t:o:ls:h" opt; do
  case $opt in
    c) CASES_FILE=$OPTARG ;;
    m) MODE=$OPTARG ;;
    C) ONLY=$OPTARG ;;
    t) TIMEOUT=$OPTARG ;;
    o) OUT_DIR=$OPTARG ;;
    s) STD=$OPTARG ;;
    l) echo "$REGISTRY" | awk -F'|' '{printf "%-11s %-40s %-58s %s\n", $1, $2, $3, ($6=="" ? "ready(外部)" : ($3 ~ /./ && system("test -x \"" $3 "\"")==0 ? "READY" : "MISSING(源码 " $6 " 未 install)"))}'; exit 0 ;;
    *) usage ;;
  esac
done

case $MODE in fsyntax|full) ;; *) echo "matrix: -m 只能是 fsyntax 或 full" >&2; exit 2 ;; esac

# ---------------------------------------------------------------- 输出目录
if [ -z "$OUT_DIR" ]; then
  OUT_DIR=$(mktemp -d "${TMPDIR:-/tmp}/clang-matrix.XXXXXX")
fi
mkdir -p "$OUT_DIR" || { echo "matrix: 无法创建输出目录 $OUT_DIR" >&2; exit 2; }
DIAG_DIR="$OUT_DIR/diag"
mkdir -p "$DIAG_DIR"

TSV="$OUT_DIR/matrix.tsv"
: > "$TSV"

# ---------------------------------------------------------------- 选编译器
selected() {
  [ -z "$ONLY" ] && return 0
  case ",$ONLY," in *",$1,"*) return 0 ;; *) return 1 ;; esac
}

# 分类：退出码 → category
#   0    ok
#   124  超时（GNU timeout 的约定）
#   139  segv   （128+11）
#   134  abort  （128+6）
#   136  abort  （128+8，SIGFPE 也按 abort 记）
#   4    只可能是 GCC 的 SIGSEGV 内部错误路径（driver 也会用它）→ ICE
#   其余 error；但若 stderr 里出现 ICE 标记，则升级为 ICE（断言版 clang 常用 rc=1）
categorize() {
  local rc=$1 errf=$2 cat
  case $rc in
    0) cat=ok ;;
    124) cat=timeout ;;
    139) cat=segv ;;
    134|136) cat=abort ;;
    4) cat=ICE ;;
    *) cat=error ;;
  esac
  if [ "$cat" != ok ] && [ -s "$errf" ]; then
    if grep -qE 'internal compiler error|编译器内部错误|PLEASE submit a bug report|Stack dump|Assertion .* failed' "$errf" 2>/dev/null; then
      [ "$cat" = error ] && cat=ICE
    fi
  fi
  printf '%s' "$cat"
}

# ---------------------------------------------------------------- 读用例
if [ ! -f "$CASES_FILE" ]; then
  echo "matrix: 找不到用例清单 $CASES_FILE" >&2; exit 3
fi

mapfile -t CASE_LINES < <(grep -vE '^[[:space:]]*(#|$)' "$CASES_FILE")

echo "=== matrix run $(date -Is)"
echo "    repo      : $REPO_DIR"
echo "    cases     : ${#CASE_LINES[@]} (from $CASES_FILE)"
if [ "$MODE" = full ]; then modedesc="full (-c, 完整编译)"; else modedesc="fsyntax (-fsyntax-only)"; fi
echo "    mode      : $modedesc, std=$STD, timeout=${TIMEOUT}s"
echo "    output    : $OUT_DIR"
echo

printf 'case\tcompiler\trc\tcategory\n' | tee "$TSV"

missing=0
notready=0
NOTREADY_IDS=""
for line in "${CASE_LINES[@]}"; do
  read -r case_id relpath <<< "$line"
  case_abs="$relpath"
  [ -f "$case_abs" ] || { case_abs="$REPO_DIR/$relpath"; }
  if [ ! -f "$case_abs" ]; then
    echo "matrix: 缺用例 $case_id -> $relpath" >&2
    missing=$((missing+1))
    continue
  fi

  while IFS='|' read -r cid cname bin cenv cargs cver; do
    [ -z "$cid" ] && continue
    selected "$cid" || continue
    if [ ! -x "$bin" ]; then
      if [ -n "$cver" ]; then
        # 每个编译器只报一次（本循环按「用例 × 编译器」展开，重复报会把 1 个说成 12 个）
        case " $NOTREADY_IDS " in
          *" $cver "*) ;;
          *) echo "matrix: [未就绪] 编译器 $cid = 源码 clang $cver，install 不存在：$bin" >&2
             echo "matrix:           补齐命令：tools/clang-build.sh $cver   （或 --until build 分次执行）" >&2
             NOTREADY_IDS="$NOTREADY_IDS $cver"; notready=$((notready+1)) ;;
        esac
      else
        echo "matrix: 编译器 $cid 不可执行：$bin" >&2
        missing=$((missing+1))
      fi
      continue
    fi

    errf="$DIAG_DIR/${case_id}.${cid}.err"
    objf="$OUT_DIR/${case_id}.${cid}.o"

    # 环境：默认清空外部污染，再叠加 registry 声明的变量
    env_args=(env -u LD_LIBRARY_PATH)
    if [ -n "$cenv" ]; then env_args+=("$cenv"); fi

    if [ "$MODE" = full ]; then
      compile_args=(-std="$STD" -c "$case_abs" -o "$objf")
    else
      compile_args=(-std="$STD" -fsyntax-only "$case_abs")
    fi

    # ==== 关键：直接取退出码，不经任何管道 ====
    timeout --signal=KILL "$TIMEOUT" "${env_args[@]}" "$bin" "${compile_args[@]}" ${cargs:-} > "$errf" 2>&1
    rc=$?
    # ==========================================

    cat=$(categorize "$rc" "$errf")
    printf '%s\t%s\t%s\t%s\n' "$case_id" "$cid" "$rc" "$cat" | tee -a "$TSV"
  done <<< "$REGISTRY"
done

echo
echo "=== 汇总（编译器 × category 计数）"
awk -F'\t' 'NR>1 { k=$2"\t"$3"\t"$4; c[k]++ }
  END { for (k in c) printf "%s\t%d\n", k, c[k] }' "$TSV" | sort

echo
echo "=== 诊断原文：$DIAG_DIR （每个 (case,compiler) 一个文件，未截断）"
nonzero=$(awk -F'\t' 'NR>1 && $3!="0" {print $1"."$2}' "$TSV" | wc -l)
echo "    非零 rc 的格子：$nonzero 个，对应诊断文件："
awk -F'\t' 'NR>1 && $3!="0" {printf "      %s.%s.err\n", $1, $2}' "$TSV" | head -40

echo
echo "=== 矩阵表"
awk -F'\t' '
  NR==1 { next }
  { cases[$1]=1; comps[$2]=1; cell[$1"\t"$2]=$3"/"$4 }
  END {
    printf "%-34s", "case"
    n=0; for (c in comps) { col[++n]=c }
    # 稳定列序
    for (i=1;i<=n;i++) for (j=i+1;j<=n;j++) if (col[i] > col[j]) { t=col[i]; col[i]=col[j]; col[j]=t }
    for (i=1;i<=n;i++) printf "%-18s", col[i]
    printf "\n"
    m=0; for (x in cases) row[++m]=x
    for (i=1;i<=m;i++) for (j=i+1;j<=m;j++) if (row[i] > row[j]) { t=row[i]; row[i]=row[j]; row[j]=t }
    for (i=1;i<=m;i++) {
      printf "%-34s", row[i]
      for (j=1;j<=n;j++) printf "%-18s", (cell[row[i]"\t"col[j]]==""?"-":cell[row[i]"\t"col[j]])
      printf "\n"
    }
  }' "$TSV"

echo
echo "=== 结果文件：$TSV"
[ "$missing" -eq 0 ] || { echo "matrix: $missing 个用例缺失" >&2; exit 3; }
if [ "$notready" -gt 0 ]; then
  echo "matrix: $notready 个编译器 install 未就绪（已显式报错跳过，未计入矩阵）" >&2
  echo "         它们的格子在上表里显示为 '-'；补齐后重跑即可，不要误读成 ok/error。" >&2
  exit 4
fi
exit 0
