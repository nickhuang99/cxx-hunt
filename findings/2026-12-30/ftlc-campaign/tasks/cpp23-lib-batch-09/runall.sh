#!/bin/bash
# runall.sh — run three-way matrix for all 20 feature dirs of cpp23-lib-batch-09
# uses FTLC_SANDBOX or creates mktemp -d /tmp/ftlc-worker-XXXXXX; final log -> ./final.log
here=$(cd "$(dirname "$0")" && pwd)
export FTLC_SANDBOX=${FTLC_SANDBOX:-$(mktemp -d /tmp/ftlc-worker-XXXXXX)}
mkdir -p "$FTLC_SANDBOX/home" "$FTLC_SANDBOX/tmp"
for d in "$here"/*/; do
  case "$d" in *__*) continue;; esac
  [ -f "$d/case.cpp" ] || continue
  echo "=== $(basename "$d")"
  "$here/run3x.sh" "$d/case.cpp"
done
echo "sandbox=$FTLC_SANDBOX"
