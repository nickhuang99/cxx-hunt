#!/bin/bash
# Called by ftlc-upstream-watch.sh when rysana-os/ftlc master moves: rebuild the source tree at the new
# commit, build stage1 with the previous binary, then run the full suite and write run-<ver>.tsv.
set -u
BASE=/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign
TREE=/home/nick/work/ftlc-upstream
LOG=$BASE/suite/baseline/upstream-rerun.log
cd $TREE || exit 1
git fetch -q origin master && git checkout -q FETCH_HEAD || { echo "$(date -Is) fetch/checkout failed" >> $LOG; exit 1; }
SHA=$(git rev-parse --short HEAD); VER=$(sed -n 's/.*ftlc_public_version = "\([^"]*\)".*/\1/p' src/version.h)
echo "$(date -Is) upstream moved to $SHA (version $VER)" >> $LOG
# build: stage1 from previous-release ftlc (0.5.6) per docs/build.md, into $TREE/build
if [ ! -x "$TREE/build/stage1" ] || [ "$(cat $TREE/build/.sha 2>/dev/null)" != "$SHA" ]; then
  mkdir -p "$TREE/build/gen"
  FTLC=/mnt/sda2/clangdev/ftlc/bin/ftlc
  FTLC_NOCACHE=1 $FTLC -std=c++23 -O3 src/tools/mkembed.cpp -o build/mkembed && build/mkembed src build/gen || { echo "$(date -Is) mkembed failed" >> $LOG; exit 1; }
  FTLC_NOCACHE=1 $FTLC -std=c++23 -O3 -Isrc -Ibuild/gen src/tools/mkimage.cpp -o build/mkimage && build/mkimage build/gen/libimage.bin build/gen/libimage_embed.cpp || exit 1
  FTLC_NOCACHE=1 $FTLC -std=c++23 -O3 -Wall -Wextra -Wno-unused-parameter -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage1 || { echo "$(date -Is) stage1 build failed" >> $LOG; exit 1; }
  echo "$SHA" > "$TREE/build/.sha"
fi
OUT="$BASE/suite/baseline/run-$VER-$SHA.tsv"
"$BASE/suite/run-suite.sh" --ftlc "$TREE/build/stage1" --jobs 8 --out "$OUT" >> $LOG 2>&1
echo "$(date -Is) suite written $OUT" >> $LOG
