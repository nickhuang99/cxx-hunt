#!/bin/bash
# dual-compile.sh — compile ONE C++ source twice and compare: g++ (primary) vs ftlc (backup verifier).
#
# Usage:  dual-compile.sh <src.cpp> [std] [extra g++ flags...]
#   std defaults to c++23; accepts "c++17" or short "17".
# Output: one TSV row on stdout (and appended to $DUAL_LEDGER if set):
#   file  std  gcc_rc  gcc_run_rc  ftlc_rc  ftlc_run_rc  verdict  note
# verdict: MATCH | DIFF_COMPILE | DIFF_RUN | DIFF_OUTPUT | GCC_FAILED_ONLY | FTLC_ONLY_FAILS
# Env:  DUAL_TIMEOUT (default 10s per run), DUAL_SYNTAX_ONLY=1 (compile only, no run),
#       DUAL_QUIET=1 (no stderr notes on terminal), DUAL_KEEP=1 (keep tmp dir),
#       FTLC_BIN (default /home/nick/opt/ftlc/current/ftlc or ftlc in PATH),
#       GCC_BIN (default g++).
# Never touches PATH; g++ stays the primary compiler. Products live in mktemp -d (sandbox).
set -u
if [ $# -lt 1 ]; then echo "usage: $0 <src.cpp> [std] [...]" >&2; exit 2; fi
SRC="$1"; shift
STD="c++23"
if [ $# -ge 1 ]; then
  case "$1" in
    c++*) STD="$1"; shift ;;
    [0-9]*) STD="c++$1"; shift ;;
    -*) : ;;
  esac
fi
EXTRA=("$@")
[ -f "$SRC" ] || { echo "no such file: $SRC" >&2; exit 2; }
SRC_ABS=$(readlink -f "$SRC")

FTLC_BIN="${FTLC_BIN:-}"
if [ -z "$FTLC_BIN" ]; then
  if [ -x /home/nick/opt/ftlc/current/ftlc ]; then FTLC_BIN=/home/nick/opt/ftlc/current/ftlc
  else FTLC_BIN=$(command -v ftlc || true); fi
fi
[ -n "$FTLC_BIN" ] && [ -x "$FTLC_BIN" ] || { echo "ftlc not found (set FTLC_BIN)" >&2; exit 2; }
GCC_BIN="${GCC_BIN:-g++}"
command -v "$GCC_BIN" >/dev/null || { echo "g++ not found" >&2; exit 2; }

TMP=$(mktemp -d "${TMPDIR:-/tmp}/dualcompile.XXXXXX")
cleanup(){ [ "${DUAL_KEEP:-0}" = "1" ] || rm -rf "$TMP"; }
trap cleanup EXIT

TO="${DUAL_TIMEOUT:-10}"
OPT="-std=$STD -O0"
SYNTAX="${DUAL_SYNTAX_ONLY:-0}"

# --- gcc pass ---
timeout 120 "$GCC_BIN" $OPT "${EXTRA[@]}" "$SRC_ABS" -o "$TMP/g.out" >"$TMP/gcc.log" 2>&1
GCC_RC=$?
GCC_RUN_RC=""; GCC_OUT=""
if [ "$SYNTAX" != "1" ] && [ "$GCC_RC" = "0" ]; then
  timeout "$TO" "$TMP/g.out" >"$TMP/gcc.run" 2>&1; GCC_RUN_RC=$?
  GCC_OUT=$(cat "$TMP/gcc.run")
fi

# --- ftlc pass (FTLC_NOCACHE=1 so no cache pollution) ---
FTLC_NOCACHE=1 timeout 120 "$FTLC_BIN" $OPT "${EXTRA[@]}" "$SRC_ABS" -o "$TMP/f.out" >"$TMP/ftlc.log" 2>&1
FTLC_RC=$?
FTLC_RUN_RC=""; FTLC_OUT=""
if [ "$SYNTAX" != "1" ] && [ "$FTLC_RC" = "0" ]; then
  timeout "$TO" "$TMP/f.out" >"$TMP/ftlc.run" 2>&1; FTLC_RUN_RC=$?
  FTLC_OUT=$(cat "$TMP/ftlc.run")
fi

# --- classify ---
VERDICT=""
NOTE=""
if [ "$SYNTAX" = "1" ]; then
  if [ "$GCC_RC" = "0" ] && [ "$FTLC_RC" = "0" ]; then VERDICT="MATCH"
  elif [ "$GCC_RC" != "0" ] && [ "$FTLC_RC" != "0" ]; then VERDICT="MATCH_REJECT"
  elif [ "$GCC_RC" = "0" ]; then VERDICT="FTLC_ONLY_FAILS"
  else VERDICT="GCC_FAILED_ONLY"; fi
else
  if [ "$GCC_RC" = "0" ] && [ "$FTLC_RC" = "0" ]; then
    if [ "$GCC_RUN_RC" = "$FTLC_RUN_RC" ] && [ "$GCC_OUT" = "$FTLC_OUT" ]; then VERDICT="MATCH"
    else VERDICT="DIFF_RUN"; NOTE="run_rc=$GCC_RUN_RC/$FTLC_RUN_RC out_md5=$(printf '%s' "$GCC_OUT" | md5sum | cut -c1-8)/$(printf '%s' "$FTLC_OUT" | md5sum | cut -c1-8)"; fi
  elif [ "$GCC_RC" = "0" ]; then
    VERDICT="FTLC_ONLY_FAILS"
    NOTE="ftlc: $(grep -m1 -E 'error' "$TMP/ftlc.log" | cut -c1-160)"
  elif [ "$FTLC_RC" = "0" ]; then
    VERDICT="GCC_FAILED_ONLY"
    NOTE="gcc: $(grep -m1 -E 'error' "$TMP/gcc.log" | cut -c1-160)"
  else
    VERDICT="MATCH_REJECT"
    NOTE="both reject (gcc: $(grep -m1 -E 'error' "$TMP/gcc.log" | cut -c1-90) | ftlc: $(grep -m1 -E 'error' "$TMP/ftlc.log" | cut -c1-90))"
  fi
fi

ROW=$(printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s' "$SRC_ABS" "$STD" "$GCC_RC" "${GCC_RUN_RC:--}" "$FTLC_RC" "${FTLC_RUN_RC:--}" "$VERDICT" "$NOTE")
printf '%s\n' "$ROW"
if [ -n "${DUAL_LEDGER:-}" ]; then
  [ -s "$DUAL_LEDGER" ] || printf 'file\tstd\tgcc_rc\tgcc_run_rc\tftlc_rc\tftlc_run_rc\tverdict\tnote\n' >> "$DUAL_LEDGER"
  printf '%s\n' "$ROW" >> "$DUAL_LEDGER"
fi
# human summary on stderr unless quiet
if [ "${DUAL_QUIET:-0}" != "1" ]; then
  echo "dual-compile: $(basename "$SRC_ABS") -std=$STD  g++ rc=$GCC_RC run=${GCC_RUN_RC:--}  |  ftlc rc=$FTLC_RC run=${FTLC_RUN_RC:--}  => $VERDICT ${NOTE:+[$NOTE]}" >&2
fi
case "$VERDICT" in MATCH|MATCH_REJECT) exit 0;; *) exit 1;; esac
