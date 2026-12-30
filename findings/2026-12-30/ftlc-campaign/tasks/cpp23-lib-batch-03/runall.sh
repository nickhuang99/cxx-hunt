#!/bin/bash
cd "$(dirname "$0")"
S=$(mktemp -d /tmp/ftlc-worker-XXXXXX)
echo "SANDBOX=$S"
for d in */; do d=${d%/}; [ -f $d/case.cpp ] || continue; echo "== $d"; ./run3x.sh $d/case.cpp $S/$d 2>&1; done
echo "ALLDONE"
