#!/bin/bash
# ftlc-diff.sh — three-way differential harness: gcc16 vs clang23 vs ftlc.  PARALLEL.
#
# Usage: ftlc-diff.sh <corpus-dir|listfile> [out.tsv] [--run] [--flags="-std=c++23 -O0"] [--jobs=N]
#
# Per file (one row): for each compiler, build (single command), classify the
# result, and with --run execute the binary and capture exit code + stdout md5.
#   build class: 0 = built, 1 = failed (if stderr has "undefined reference" and
#   no other error, the failure is a link failure -> link=1 cc=0)
#
# Verdict:
#   agree            all three build (or fail) alike and run alike
#   DIFF-COMPILE     gcc and clang agree, ftlc differs (candidate bug)
#   DIFF-RUN         all three build and gcc==clang run, ftlc run differs (candidate bug)
#   DIFF-ALL         gcc!=clang (corpus-dependent; not a ftlc candidate by itself)
#   ftlc-unsupported ftlc emitted "does not support <feature>"
#
# Measured environment (HP 2026-12-30):
#   gcc16  : /mnt/sda1/gccdev/install/bin/g++    run needs LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
#   clang23: build/clang-23.1.7/bin/clang-23    needs -isystem c++/11 + -L gcc/11 -lstdc++
#   ftlc   : /mnt/sda2/clangdev/ftlc/bin/ftlc    0.5.5 static, whole-program
set -u

GCC=${GCC:-/mnt/sda1/gccdev/install/bin/g++}
CLANG=${CLANG:-/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23}
FTLC=${FTLC:-/mnt/sda2/clangdev/ftlc/bin/ftlc}
RUNLIB=/mnt/sda1/gccdev/install/lib64
CLANG_INC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11"
CLANG_LINK="-L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++"
FLAGS="-std=c++23 -O0"
RUN=0
JOBS=$(nproc 2>/dev/null || echo 4)

args=()
for a in "$@"; do
  case "$a" in
    --run) RUN=1 ;;
    --flags=*) FLAGS="${a#--flags=}" ;;
    --jobs=*) JOBS="${a#--jobs=}" ;;
    *) args+=("$a") ;;
  esac
done
IN="${args[0]:-}"; OUT="${args[1]:-}"
[ -n "$IN" ] || { echo "usage: ftlc-diff.sh <dir|listfile> [out.tsv] [--run] [--flags=...] [--jobs=N]" >&2; exit 2; }

TMP=$(mktemp -d /tmp/ftlc-diff.XXXXXX)
trap 'rm -rf "$TMP"' EXIT

if [ -d "$IN" ]; then
  find "$IN" -type f \( -name '*.cpp' -o -name '*.C' -o -name '*.cc' \) | sort > "$TMP/list"
else
  cp "$IN" "$TMP/list"
fi
[ -n "$OUT" ] || OUT="${IN%/}/ftlc-diff.tsv"

one() {
  local f="$1" d="$2" run="$3" flags="$4"
  local h; h=$(printf '%s' "$f" | md5sum | cut -c1-10)
  local w="$d/$h"; mkdir -p "$w"
  local err=""

  # gcc
  $GCC $flags "$f" -o "$w/g" >/dev/null 2>"$w/g.err"; local brc=$?
  local gcc_cc=0 gcc_lk=0
  [ $brc -ne 0 ] && { if grep -q 'undefined reference' "$w/g.err" && ! grep -qE 'error:' "$w/g.err"; then gcc_lk=1; else gcc_cc=1; fi; }
  # clang
  $CLANG $flags $CLANG_INC "$f" -o "$w/c" $CLANG_LINK >/dev/null 2>"$w/c.err"; brc=$?
  local cl_cc=0 cl_lk=0
  [ $brc -ne 0 ] && { if grep -q 'undefined reference' "$w/c.err" && ! grep -qE 'error:' "$w/c.err"; then cl_lk=1; else cl_cc=1; fi; }
  # ftlc (whole-program build)
  $FTLC $flags "$f" -o "$w/f" >/dev/null 2>"$w/f.err"; brc=$?
  local ft_cc=0 ft_lk=0
  [ $brc -ne 0 ] && { if grep -q 'undefined reference' "$w/f.err" && ! grep -qE 'error:' "$w/f.err"; then ft_lk=1; else ft_cc=1; fi; }
  if [ $brc -ne 0 ]; then err=$(head -c 200 "$w/f.err" | tr '\n\t' '  '); fi

  local r_g="" r_c="" r_f="" o_g="" o_c="" o_f=""
  if [ "$run" = "1" ]; then
    [ $gcc_cc -eq 0 ] && [ $gcc_lk -eq 0 ] && [ -x "$w/g" ] && { LD_LIBRARY_PATH=$RUNLIB "$w/g" >"$w/g.out" 2>/dev/null; r_g=$?; o_g=$(md5sum "$w/g.out" | cut -d' ' -f1); }
    [ $cl_cc -eq 0 ] && [ $cl_lk -eq 0 ] && [ -x "$w/c" ] && { LD_LIBRARY_PATH=$RUNLIB "$w/c" >"$w/c.out" 2>/dev/null; r_c=$?; o_c=$(md5sum "$w/c.out" | cut -d' ' -f1); }
    [ $ft_cc -eq 0 ] && [ $ft_lk -eq 0 ] && [ -x "$w/f" ] && { LD_LIBRARY_PATH=$RUNLIB "$w/f" >"$w/f.out" 2>/dev/null; r_f=$?; o_f=$(md5sum "$w/f.out" | cut -d' ' -f1); }
  fi

  local verdict="agree" same_out=""
  if [ "$gcc_cc" = "$cl_cc" ] && [ "$gcc_cc" != "$ft_cc" ]; then verdict="DIFF-COMPILE"
  elif [ "$gcc_cc" != "$cl_cc" ]; then verdict="DIFF-ALL"
  elif [ "$gcc_cc" = "0" ] && [ "$gcc_lk" = "$cl_lk" ] && [ "$gcc_lk" != "$ft_lk" ]; then verdict="DIFF-LINK"
  elif [ "$gcc_cc" = "0" ] && [ "$gcc_lk" = "0" ] && [ "$cl_lk" = "0" ] && [ "$ft_lk" = "0" ] && [ "$run" = "1" ]; then
    if [ "$o_g" = "$o_c" ] && [ "$o_f" = "$o_g" ] && [ "$r_g" = "$r_c" ] && [ "$r_f" = "$r_g" ]; then same_out=1
    else same_out=0; if [ "$o_g" = "$o_c" ] && [ "$r_g" = "$r_c" ]; then verdict="DIFF-RUN"; fi; fi
  fi
  if { [ "$ft_cc" != "0" ] || [ "$ft_lk" != "0" ]; } && grep -q 'does not support' "$w/f.err" 2>/dev/null; then verdict="ftlc-unsupported"; fi

  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' \
    "$f" "$gcc_cc" "$cl_cc" "$ft_cc" "$gcc_lk" "$cl_lk" "$ft_lk" "$r_g" "$r_c" "$r_f" "$same_out" "$verdict" "$err"
}

export -f one
export GCC CLANG FTLC RUNLIB CLANG_INC CLANG_LINK FLAGS RUN

{
  printf 'file\tgcc_cc\tclang_cc\tftlc_cc\tgcc_lk\tclang_lk\tftlc_lk\tgcc_run\tclang_run\tftlc_run\tsame_out\tverdict\terr\n'
  cat "$TMP/list" | xargs -P "$JOBS" -I{} bash -c 'one "$@"' _ {} "$TMP" "$RUN" "$FLAGS"
} > "$OUT"
echo "wrote $OUT ($(wc -l < "$OUT") lines)"
