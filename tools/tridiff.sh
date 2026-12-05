#!/bin/bash
# tridiff.sh — 四通道差分比对器：gcc16 driver / gcc16 cc1plus 直调 / gcc11 / clang13
#
# 输出固定 7 列 TSV：
#   file  driver  cc1plus  qflag  gcc11  clang  verdict
#
# 结构性避免两类历史判据错误（见 tools/README.md）：
#   坑 A  cc1plus 直调不继承 driver 的 include 搜索路径 → 假差异。
#         这里不硬写 -I 目录，而是按 driver 自己传给 cc1plus 的方式重建：
#         -iprefix <install>/lib/gcc/<triple>/<ver>/  -imultiarch <triple>  -D_GNU_SOURCE
#         iprefix 由 CC1 路径推导，因此 install 目录搬家后仍然一致。
#         必要时 --include-check 直接对比两边的 #include 搜索表（diff 为空才算修好）。
#   坑 B  退出码不得经管道取（`cmd | head; echo $?` 拿的是 head 的码）。
#         这里每个通道一律 `cmd >/dev/null 2>&1; rc=$?`，重定向后取 $?，永不经管道。
#
# 零新依赖：bash + coreutils（timeout/dirname/basename/find/sort/diff）。

set -u

# ---- 编译器（仓库外，路径可用环境变量覆盖）---------------------------------
G16=${G16:-/mnt/sda1/gccdev/install/bin/g++}
CC1=${CC1:-/mnt/sda1/gccdev/install/libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus}
G11=${G11:-/usr/bin/g++}
CLANG=${CLANG:-/usr/local/bin/clang++}
LD_LIBRARY_PATH=${LD_LIBRARY_PATH:-/mnt/sda1/gccdev/install/lib64}
export LD_LIBRARY_PATH

STD=c++20
TIMEOUT=20
HEADER=1
INCLUDE_CHECK=0
VERBOSE=0

# clang13 的 libstdc++ 头文件不在默认搜索路径里，必须显式给（否则假 rc=1）
CLANG_INC=(-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11)

usage() {
  cat <<'EOF'
用法: tools/tridiff.sh [选项] <file.C|目录>...

四通道差分比对器，输出固定 7 列 TSV（file driver cc1plus qflag gcc11 clang verdict）。

选项:
  --std=<标准>        传给四个通道的语言标准（默认 c++20）
  --timeout=<秒>      每个通道的超时（默认 20）
  --include-check     先对比 driver 与 cc1plus 的 <...> 搜索表，不一致则在 stderr 报警
  --no-header         不输出表头行
  -v, --verbose       把每个通道的 rc 原值打到 stderr（归一化前后的对照）
  -h, --help          本帮助

退出码: 0 = 所有文件比对完成（verdict 由 TSV 表达，不代表用例通过）；
        2 = 参数错误 / 输入文件不存在；3 = 某个通道的可执行文件缺失。

通道:
  driver   gcc16 driver  -fsyntax-only
  cc1plus  gcc16 cc1plus 直调（rebuild driver 的 include 搜索路径，见坑 A）
  qflag    gcc16 driver + -Q（打印启用选项，走另一条 driver→cc1 路径）
  gcc11    系统 g++-11 -fsyntax-only
  clang    clang++ -fsyntax-only + 显式 libstdc++-11 include
EOF
}

# ---- 参数 ----------------------------------------------------------------
FILES=()
for a in "$@"; do
  case "$a" in
    --std=*)            STD="${a#*=}" ;;
    --timeout=*)        TIMEOUT="${a#*=}" ;;
    --include-check)    INCLUDE_CHECK=1 ;;
    --no-header)        HEADER=0 ;;
    -v|--verbose)       VERBOSE=1 ;;
    -h|--help)          usage; exit 0 ;;
    --)                 shift; while [ $# -gt 0 ]; do FILES+=("$1"); shift; done ;;
    -*)                 echo "tridiff: 未知选项 $a" >&2; usage >&2; exit 2 ;;
    *)                  FILES+=("$a") ;;
  esac
done

[ ${#FILES[@]} -eq 0 ] && { usage >&2; exit 2; }

for bin in "$G16" "$CC1" "$G11" "$CLANG"; do
  [ -x "$bin" ] || { echo "tridiff: 通道可执行文件缺失: $bin" >&2; exit 3; }
done

# ---- 退出码归一化 --------------------------------------------------------
# 语义：0 正常 / 1 诊断错误(被拒) / 4 gcc ICE / 124 超时 / 134 SIGABRT / 139 SIGSEGV
# 其它 >=128 的按 128+信号 原样保留；其余原样保留（不吞信息）。
normalize() {
  local rc=$1
  case "$rc" in
    0|1|4|124|134|139) echo "$rc" ;;
    *)                 echo "$rc" ;;
  esac
}

# 单个通道：重定向后取 $?，绝不经管道（坑 B）
run_channel() {
  timeout "$TIMEOUT" "$@" >/dev/null 2>&1
  echo $?
}

# ---- cc1plus 直调参数：重建 driver 自己的 include 搜索路径（坑 A）---------
# 历史错误：手写 `cc1plus -fsyntax-only f.C`，结果是 type_traits 找不到 →
#   driver rc=0 而 cc1plus rc=1，被误读成"差异"。
# 手写 -I<dir> 也不可靠：driver 的搜索表里有 -imultiarch 带来的
#   /usr/include/<triple>、-iprefix 派生的 c++/backward、include-fixed 等，
#   少一条就 fatal error（bits/wordsize.h 找不到）。
# 结构性修法：不问人，问 driver 自己 —— `g++ -### ` 打印的就是它即将执行的
#   cc1plus 完整 argv（含 -imultiarch / -iprefix / -D_GNU_SOURCE / -std），
#   把那一行原样重放，include 语义与 driver 逐字一致，且 install 目录搬家后依然一致。
#
# CC1 = <P>/libexec/gcc/<triple>/<ver>/cc1plus —— 仅作为 fallback 的推导源与存在性检查
CC1_DIR=$(dirname "$CC1")                       # <P>/libexec/gcc/<triple>/<ver>
TRIPLE=$(basename "$(dirname "$CC1_DIR")")      # <triple>
VER=$(basename "$CC1_DIR")                      # <ver>
# 往上四层才是 install 根： <ver> -> <triple> -> gcc -> libexec -> <P>
PREFIX=$(dirname "$(dirname "$(dirname "$(dirname "$CC1_DIR")")")")
IPREFIX="$PREFIX/lib/gcc/$TRIPLE/$VER/"

# 抽 driver 的 cc1plus argv（去引号、压空白）。失败时输出空串。
cc1plus_argv() {  # cc1plus_argv <file>
  "$G16" "-std=$STD" -fsyntax-only -### "$1" 2>&1 \
    | grep -F 'cc1plus ' | head -1 \
    | sed 's/"//g; s/^ *//; s/ *$//'
}

cc1plus_run() {  # cc1plus_run <file>
  local f=$1 argv
  argv=$(cc1plus_argv "$f")
  if [ -n "$argv" ] && [ "$f" = "${f//[[:space:]]/}" ]; then
    # 重放：argv 已去掉引号，逐词还原（路径无空白时安全）
    local -a a=()
    read -r -a a <<< "$argv"
    [ "$VERBOSE" -eq 1 ] && echo "tridiff: cc1plus 重放 driver argv: ${a[*]}" >&2
    run_channel "${a[@]}"
    return
  fi
  # fallback：推导 -iprefix 重建（路径含空白，或 -### 抽取失败）
  echo "tridiff: 警告 $f 无法重放 driver argv，退化为 -iprefix 重建（可能缺 /usr/include/$TRIPLE）" >&2
  run_channel "$CC1" -quiet -imultiarch "$TRIPLE" -iprefix "$IPREFIX" -D_GNU_SOURCE \
              "-std=$STD" -fsyntax-only -isystem "/usr/include/$TRIPLE" "$f"
}

# ---- 可选：把两边的 <...> 搜索表 diff 出来（坑 A 的自证）------------------
# 用同一个文件取表：driver 侧走 -v，cc1plus 侧重放 driver 的 argv 再追加 -v。
# 坑 A 的验收标准是"cc1plus 看到的是同一批头文件"，因此比较的是路径**集合**
# （readlink -f 归一软链 + sort），不是字面顺序：driver 会把 <P>/include 插在
# 系统链中间，而 -isystem 只能放最前，顺序差异不影响能否找到 type_traits。
pick_list() {   # 读流 → 归一化后的 include 目录列表（已排序）
  sed -n '/#include <\.\.\.> search starts here:/,/End of search list\./p' \
    | grep '^ /\|^/' | sed 's/^ *//' \
    | while IFS= read -r d; do readlink -f "$d" 2>/dev/null || echo "$d"; done \
    | sort -u
}
include_list_driver() {   # include_list_driver <file>
  "$G16" "-std=$STD" -fsyntax-only -v "$1" 2>&1 | pick_list
}
include_list_cc1plus() {  # include_list_cc1plus <file>
  local f=$1 argv p
  argv=$(cc1plus_argv "$f")
  [ -z "$argv" ] && return 1
  local -a a=() b=()
  read -r -a a <<< "$argv"
  local i=0 drop=0
  while [ $i -lt ${#a[@]} ]; do
    case "${a[$i]}" in
      # -dumpdir 的值会让 cc1plus 在工作目录里写出 a-<base>.s；-o 的目标同理。
      # 取搜索表时把这两对整对丢掉，最后强制 -o /dev/null，保证零副作用。
      -o|-dumpdir) drop=1 ;;
      *)  if [ $drop -eq 1 ]; then drop=0; else b+=("${a[$i]}"); fi ;;
    esac
    i=$((i+1))
  done
  # 补 driver 额外塞给 cc1plus 的那条 <P>/include（-### 的 argv 里不出现，
  # 由 -iprefix 派生注入），否则 type_traits 链会缺 bits/os_defines.h
  "${b[@]}" -isystem "$PREFIX/include" -o /dev/null -v 2>&1 | pick_list
}
check_includes() {   # check_includes <file>
  local f=$1 d c df
  d=$(include_list_driver "$f")
  c=$(include_list_cc1plus "$f")
  if ! df=$(diff <(echo "$d") <(echo "$c") 2>&1); then
    echo "tridiff: 警告 driver 与 cc1plus 的 include 搜索表不一致（cc1plus 通道结果不可信）:" >&2
    echo "$df" >&2
    return 1
  fi
  echo "tridiff: include 搜索表一致（$(echo "$d" | grep -c .) 条路径逐字相同）" >&2
  return 0
}

# ---- verdict 分类 --------------------------------------------------------
is_crash() { case "$1" in 4|134|139) return 0 ;; *) return 1 ;; esac; }
# 分类只看"接受 vs 不接受"与"是否崩溃"两类事实，不看具体码值。
# 注意 gcc16 有 3 个通道（driver/cc1plus/qflag），三者不一致时不能代表 gcc16 整体
# 说话 → 归 other，并在 README 里说明 other 常是 gcc16 内部通道分歧（如 -Q 触发
# ICE 而 driver 正常，p102624 实测就是这种）。
verdict_of() {
  local d=$1 c=$2 q=$3 g=$4 cl=$5
  local g16_crash=0 g11_crash=0 cl_crash=0
  local g16_nz=0 g16_all_nz=1 g16_all_z=1
  for x in "$d" "$c" "$q"; do
    is_crash "$x" && g16_crash=1
    [ "$x" -ne 0 ] && g16_nz=1 || g16_all_nz=0
    [ "$x" -eq 0 ] && : || g16_all_z=0
  done
  is_crash "$g"  && g11_crash=1
  is_crash "$cl" && cl_crash=1
  # 超时 = 不可判定，不得冒充 agree/gcc16-reject-clang-accept
  local any_timeout=0
  for x in "$d" "$c" "$q" "$g" "$cl"; do [ "$x" -eq 124 ] && any_timeout=1; done
  if [ $any_timeout -eq 1 ] && [ $g16_crash -eq 0 ] && [ $g11_crash -eq 0 ] && [ $cl_crash -eq 0 ]; then
    echo other; return
  fi

  # 1) 四方全崩：gcc16 任一路崩 + gcc11 崩/ICE + clang 也不接受
  if [ $g16_crash -eq 1 ] && [ $g11_crash -eq 1 ] && [ "$cl" -ne 0 ]; then
    echo all-crash; return
  fi
  # 2) 只有 gcc16 崩，gcc11 与 clang 都不崩（正常接受或正常报错）
  if [ $g16_crash -eq 1 ] && [ $g11_crash -eq 0 ] && [ $cl_crash -eq 0 ]; then
    echo gcc16-only-crash; return
  fi
  # 3) gcc16 三个通道一致拒（非崩溃）、clang 接受 —— 误拒/假阳性候选
  if [ $g16_all_nz -eq 1 ] && [ $g16_crash -eq 0 ] && [ "$cl" -eq 0 ]; then
    echo gcc16-reject-clang-accept; return
  fi
  # 4) 全体一致：五列都是 0，或五列都非 0 且无崩溃
  if [ $g16_all_z -eq 1 ] && [ "$g" -eq 0 ] && [ "$cl" -eq 0 ]; then
    echo agree; return
  fi
  if [ $g16_all_nz -eq 1 ] && [ $g16_crash -eq 0 ] \
     && [ "$g" -ne 0 ] && [ "$cl" -ne 0 ] && [ $g11_crash -eq 0 ] && [ $cl_crash -eq 0 ]; then
    echo agree; return
  fi
  echo other
}

# ---- 展开输入 ------------------------------------------------------------
TARGETS=()
for f in "${FILES[@]}"; do
  if [ -d "$f" ]; then
    while IFS= read -r p; do TARGETS+=("$p"); done \
      < <(find "$f" -type f \( -name '*.C' -o -name '*.cc' -o -name '*.cpp' -o -name '*.cxx' \) | sort)
  elif [ -f "$f" ]; then
    TARGETS+=("$f")
  else
    echo "tridiff: 输入不存在: $f" >&2; exit 2
  fi
done
[ ${#TARGETS[@]} -eq 0 ] && { echo "tridiff: 没有可比的 C++ 文件" >&2; exit 0; }

[ "$INCLUDE_CHECK" -eq 1 ] && check_includes "${TARGETS[0]}"

# ---- 主循环 --------------------------------------------------------------
[ "$HEADER" -eq 1 ] && printf 'file\tdriver\tcc1plus\tqflag\tgcc11\tclang\tverdict\n'

for f in "${TARGETS[@]}"; do
  d=$(run_channel "$G16" "-std=$STD" -fsyntax-only "$f")
  c=$(cc1plus_run "$f")
  q=$(run_channel "$G16" "-std=$STD" -Q -fsyntax-only "$f")
  g=$(run_channel "$G11" "-std=$STD" -fsyntax-only "$f")
  cl=$(run_channel "$CLANG" "-std=$STD" "${CLANG_INC[@]}" -fsyntax-only "$f")

  [ "$VERBOSE" -eq 1 ] && printf 'tridiff: %s 原始 rc driver=%s cc1plus=%s qflag=%s gcc11=%s clang=%s\n' \
      "$f" "$d" "$c" "$q" "$g" "$cl" >&2

  d=$(normalize "$d"); c=$(normalize "$c"); q=$(normalize "$q")
  g=$(normalize "$g"); cl=$(normalize "$cl")
  v=$(verdict_of "$d" "$c" "$q" "$g" "$cl")

  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$f" "$d" "$c" "$q" "$g" "$cl" "$v"
done
