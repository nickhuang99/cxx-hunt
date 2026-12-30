#!/bin/bash
# run-suite.sh — FTLC full regression suite (all tested cases: language + library).
#
# Usage: run-suite.sh [--ftlc BIN] [--baseline FILE] [--out FILE] [--jobs N] [--limit N] [--kind lang|lib]
#
# For each manifest row it compiles the minimal source with ftlc (-std=c++NN -O0, FTLC_NOCACHE=1) and compares the
# compile rc with the baseline (manifest baseline_ftlc_rc = 0 means "previously passing"):
#   PASS        ftlc rc == baseline rc
#   REGRESSION  baseline rc == 0 and now ftlc rc != 0   (a previously passing case broke)
#   EXPECTATION-STALE  baseline rc == 0, now rc != 0, but manifest note marks the case EXPECTATION-STALE
#                      (old expectation vs newer compiler behavior — not a compiler regression)
#   FIXED       baseline rc != 0 and now ftlc rc == 0   (previously failing, now compiles)
#   NEW-FAIL    baseline rc != 0 and now rc != baseline rc and != 0 (changed error, still failing)
#   SKIP        source missing / compile timed out
# Output: counts + seconds, and a TSV with one row per case (written to --out or /tmp/run-suite-<ver>.tsv).
set -u
cd "$(dirname "$0")"
SUITE_DIR="$PWD"
FTLC=/mnt/sda2/clangdev/ftlc/bin/ftlc
OUT=""; JOBS=$(nproc 2>/dev/null || echo 4); LIMIT=0; KIND=""; MANIFEST="manifest.tsv"
while [ $# -gt 0 ]; do
  case "$1" in
    --ftlc) FTLC="$2"; shift 2;;
    --out) OUT="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --limit) LIMIT="$2"; shift 2;;
    --kind) KIND="$2"; shift 2;;
    --manifest) MANIFEST="$2"; shift 2;;
    *) echo "unknown arg $1" >&2; exit 2;;
  esac
done
VER=$(FTLC_NOCACHE=1 "$FTLC" --version 2>/dev/null | head -1)
case "$FTLC" in *stage1*|*stage2*|*stage0*) BUILD="stage1";; *) BUILD="binary";; esac
[ -z "$OUT" ] && OUT="/tmp/run-suite-$(echo "$VER" | tr -c 'a-zA-Z0-9.' '_').tsv"
TMP=$(mktemp -d /tmp/ftlc-suite-XXXXXX)
start=$(date +%s)
one() {
  cid="$1" kind="$2" std="$3" src="$4" flags="$5" bv="$6" brc="$7" extra="$8" stale="$9"
  case "$src" in /*) ;; *) if [ -n "${CASEROOT:-}" ]; then src="$CASEROOT/$src"; else src="../$src"; fi;; esac
  if [ ! -f "$src" ]; then echo -e "$cid\t$kind\t$std\tSKIP\tNA\t$brc\t$bv\tsrc missing\t$BUILD"; return; fi
  srcdir=$(dirname "$src")
  allsrc="$src"
  [ -n "$extra" ] && for e in $extra; do allsrc="$allsrc $srcdir/$e"; done
  timeout 60 env FTLC_NOCACHE=1 "$FTLC" $flags $allsrc -o "$TMP/$(echo "$cid"|md5sum|cut -c1-12)" >/dev/null 2>&1; rc=$?
  [ $rc -eq 124 ] && { echo -e "$cid\t$kind\t$std\tSKIP\t124\t$brc\t$bv\ttimeout\t$BUILD"; return; }
  if [ "$rc" = "$brc" ]; then st=PASS
  elif [ "$brc" = "0" ] && [ "$stale" = "1" ]; then st=EXPECTATION-STALE
  elif [ "$brc" = "0" ]; then st=REGRESSION
  elif [ "$rc" = "0" ]; then st=FIXED
  else st=NEW-FAIL; fi
  echo -e "$cid\t$kind\t$std\t$st\t$rc\t$brc\t$bv\t\t$BUILD"
}
export -f one; export FTLC TMP BUILD
# external manifest: src paths are resolved relative to $CASEROOT (default: parent of manifest dir) if set
if [ -z "${CASEROOT:-}" ]; then CASEROOT="$(cd "$(dirname "$MANIFEST")" && pwd)/.."; fi
export CASEROOT
awk -F'\t' -v kind="$KIND" -v lim="$LIMIT" 'NR>1 && (kind=="" || $2==kind){ if(lim>0 && n>=lim) exit; n++; note=$13; st=(note ~ /^EXPECTATION-STALE/)?"1":"0"; print $1"\x1f"$2"\x1f"$3"\x1f"$6"\x1f"$7"\x1f"$8"\x1f"$9"\x1f"$12"\x1f"st}' "$MANIFEST" \
  | xargs -P "$JOBS" -d '\n' -I{} bash -c 'IFS=$'"'"'\x1f'"'"' read -r a b c d e f g h i <<< "$1"; one "$a" "$b" "$c" "$d" "$e" "$f" "$g" "$h" "$i"' _ {} \
  > "$TMP/out.tsv"
{ printf 'case_id\tkind\tstd\tstatus\tftlc_rc\tbaseline_rc\tbaseline_verdict\tnote\tbuild\n'; cat "$TMP/out.tsv"; } > "$OUT"
secs=$(( $(date +%s) - start ))
python3 - "$OUT" "$VER" "$secs" <<'PY'
import sys,collections
f,ver,secs=sys.argv[1],sys.argv[2],sys.argv[3]
rows=[l.rstrip('\n').split('\t') for l in open(f)][1:]
c=collections.Counter(r[3] for r in rows)
print(f'ftlc: {ver}')
print(f'cases={len(rows)} PASS={c["PASS"]} REGRESSION={c["REGRESSION"]} EXPECTATION-STALE={c["EXPECTATION-STALE"]} FIXED={c["FIXED"]} NEW-FAIL={c["NEW-FAIL"]} SKIP={c["SKIP"]} seconds={secs}')
print(f'out: {f}')
for r in rows:
    if r[3]=='REGRESSION': print('  REGRESSION', r[0], 'rc', r[4], 'baseline', r[5])
PY
rm -rf "$TMP"
