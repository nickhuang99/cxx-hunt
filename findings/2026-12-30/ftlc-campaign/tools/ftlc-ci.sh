#!/bin/bash
# ftlc-ci.sh — FTLC CI pipeline (draft v1, 2026-12-30).
#
# What it does:
#   1) fetch the latest master sha from GitHub (API; github.com direct is blocked on HP)
#   2) keep an immutable per-revision source tree  <ROOT>/src/<sha12>/
#   3) build it into                              <ROOT>/versions/<sha12>/ftlc
#      (never touches a version that is being tested: each sha is its own dir)
#   4) publish a symlink                          <ROOT>/current -> versions/<sha12>
#      only if the previous symlink is not "pinned" by a running test (see PIN)
#   5) record every build in <ROOT>/builds.tsv
#
# Usage:
#   ftlc-ci.sh build [<sha>]         build a revision (default: latest master)
#   ftlc-ci.sh list                  list built revisions
#   ftlc-ci.sh use <sha12|version>   point <ROOT>/current at a built revision
#   ftlc-ci.sh verify <case.cpp> [<sha12>]   bug-fix check: run case on current and on <sha12>
#
# Bootstrap note (measured 2026-12-30):
#   docs/build.md says stage0 needs GCC 14+ (src/support/sanity.h:13 refuses GCC < 14 / Clang < 18).
#   g++ 14.4.0 fails with an internal compiler error (sema_library.cpp:4610 segfault, lambda_expr_this_capture);
#   g++ 15.3.0 / 16.2.0 and clang 23.1.7 pass -fsyntax-only on src/unity.cpp.
#   Therefore this script bootstraps with gcc 16.2.0 (or the installed ftlc for stage1).
set -u

ROOT=${FTLC_CI_ROOT:-/mnt/sda2/clangdev/ftlc}
SRC_REMOTE=https://github.com/rysana-os/ftlc
BOOT_GCC=${BOOT_GCC:-/mnt/sda1/gccdev/install/bin/g++}
BOOT_FTLC=${BOOT_FTLC:-/mnt/sda2/clangdev/ftlc/bin/ftlc}
RUNLIB=/mnt/sda1/gccdev/install/lib64
API=https://api.github.com/repos/rysana-os/ftlc

latest_sha() {
  curl -s -m 20 "$API/commits/master" | python3 -c 'import json,sys;print(json.load(sys.stdin)["sha"])'
}

cmd_build() {
  local sha="${1:-$(latest_sha)}"
  local s12="${sha:0:12}"
  local vdir="$ROOT/versions/$s12"
  mkdir -p "$ROOT/src" "$ROOT/versions"
  if [ -x "$vdir/ftlc" ]; then echo "already built: $vdir/ftlc"; return 0; fi

  local sdir="$ROOT/src/$s12"
  if [ ! -d "$sdir/src" ]; then
    mkdir -p "$sdir.tmp"
    # tarball of that sha (API endpoint, no git clone needed)
    curl -sL -m 300 "https://api.github.com/repos/rysana-os/ftlc/tarball/$sha" \
      | tar -xz --strip-components=1 -C "$sdir.tmp" || { echo "download failed"; return 1; }
    mv "$sdir.tmp" "$sdir"
  fi

  # gen must be populated BEFORE stage0: unity.cpp includes build/gen/ftlc_src_digest.h and
  # build/gen/libimage_embed.cpp. Order (docs/build.md + measured 2026-12-30):
  #   mkembed -> gen (digest + embedded library) -> mkimage -> libimage bins -> stage0 -> stage1
  ( set -e
    cd "$sdir"
    mkdir -p build/gen
    # mkembed/mkimage are built by the already-installed ftlc (works without gen);
    # the full compiler needs build/gen first.
    "$BOOT_FTLC" -std=c++23 -O3 src/tools/mkembed.cpp -o build/mkembed
    build/mkembed src build/gen
    "$BOOT_FTLC" -std=c++23 -O3 -Isrc -Ibuild/gen src/tools/mkimage.cpp -o build/mkimage
    build/mkimage build/gen/libimage.bin build/gen/libimage_embed.cpp
    env LD_LIBRARY_PATH=$RUNLIB "$BOOT_GCC" -std=c++23 -O0 -w -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage0
    build/stage0 -std=c++23 -O3 -Wall -Wextra -Wno-unused-parameter -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage1
  ) || { echo "build failed for $s12"; return 1; }

  mkdir -p "$vdir"
  cp "$sdir/build/stage1" "$vdir/ftlc"
  local utc; utc=$(date -u +%FT%TZ)
  printf '%s\t%s\t%s\t%s\n' "$s12" "$sha" "$utc" "$vdir/ftlc" >> "$ROOT/builds.tsv"
  echo "built $vdir/ftlc  ($("$vdir/ftlc" --version 2>/dev/null | head -1))"
  # only repoint current if not pinned
  if [ -f "$ROOT/PIN" ]; then
    echo "current symlink NOT moved (pinned by $ROOT/PIN: $(cat "$ROOT/PIN"))"
  else
    ln -sfn "versions/$s12" "$ROOT/current"
  fi
}

cmd_list() {
  cat "$ROOT/builds.tsv" 2>/dev/null || echo "(no builds)"
  [ -L "$ROOT/current" ] && echo "current -> $(readlink "$ROOT/current")" || echo "current: (unset)"
}

cmd_use() {
  local s12="${1:?usage: ftlc-ci.sh use <sha12>}"
  [ -x "$ROOT/versions/$s12/ftlc" ] || { echo "not built: $s12"; return 1; }
  [ -f "$ROOT/PIN" ] && { echo "refusing: pinned by $(cat "$ROOT/PIN")"; return 1; }
  ln -sfn "versions/$s12" "$ROOT/current"
  echo "current -> $(readlink "$ROOT/current")"
}

cmd_verify() {
  local case="$1" s12="${2:-}"
  [ -n "$s12" ] || s12=$(basename "$(readlink "$ROOT/current")")
  echo "case: $case"
  for v in "$ROOT/versions/$s12/ftlc" "$ROOT/current/ftlc"; do
    [ -x "$v" ] || continue
    echo "--- $v ($("$v" --version 2>/dev/null | head -1))"
    env FTLC_NOCACHE=1 "$v" -std=c++23 -O0 "$case" -o /tmp/ftlc-ci-verify.out 2>&1 | head -3
    echo "rc=$?"
  done
}

case "${1:-}" in
  build) cmd_build "${2:-}" ;;
  list) cmd_list ;;
  use) cmd_use "${2:-}" ;;
  verify) shift; cmd_verify "$@" ;;
  *) sed -n '2,30p' "$0" ;;
esac
