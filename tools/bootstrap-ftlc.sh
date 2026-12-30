#!/bin/bash
# bootstrap-ftlc.sh — fully automated FTLC bootstrap build (official docs/build.md pipeline).
#
#   bootstrap-ftlc.sh --version 0.5.8 --seed auto|download:<ver>|/path/to/ftlc|gxx
#                     [--out DIR] [--work DIR] [--json FILE] [--check]
#
# Pipeline (each step records sha256/size/seconds into the result JSON):
#   source = git archive <tag> from the local mirror ~/work/ftlc-upstream (or GitHub tarball)
#   seed   = an existing ftlc binary (auto: official checksum table / local built one;
#            download:<ver>: download official x64-linux + verify against checksums.txt;
#            gxx: no ftlc — build stage0 with g++ >= 15 (14.4.0 ICEs on 0.5.8), then stage1 from stage0)
#   mkembed/mkimage (by seed/g++) -> stage1 -> rtmemo record (train/*.c|*.cpp -O0/-O3)
#   -> mkembed --rtmemo -> memo=-DFTLC_RTMEMO_IMAGE=sha(rtmemo.inc) -> stage2 -> stage3 -> cmp
#   --check: compare stage2 sha256 with the official release checksums.txt (fetched if possible;
#            embedded table as fallback) and report OK/DIFF with a diagnosis.
# Zero manual steps. Exit 0 when the build finished (regardless of --check result); exit 2 on build error.
set -u
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}

# --- embedded official checksums (x64-linux) + tag commits (verified 2026-12-31) ---
OFFICIAL_X64_SHA_055=2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7
OFFICIAL_X64_SHA_056=91c97fe194d2c23e0bd867b0983c1918a4f867c1cc067c904f2a988d5a6b2004
OFFICIAL_X64_SHA_057=b8077dbda8b938508c9f225ef264512b1f9ce184f72baf5b6abd67557f0de793
OFFICIAL_X64_SHA_058=7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13
TAG_055=04df8fc49ed89a7cdd3d308a9ba25953f9fbec10
TAG_056=825858951bcc5445ef3fbf75196cb153b28b83dc
TAG_057=b4d0130073301882fcef1bbd54048f210fa94761
TAG_058=5028e2fc99af1d34d73efc2f833dcba5f1f20f1d

VERSION=""; SEED="auto"; OUT=""; WORK=""; JSONF=""; CHECK=0
while [ $# -gt 0 ]; do
  case "$1" in
    --version) VERSION="$2"; shift 2;;
    --seed) SEED="$2"; shift 2;;
    --out) OUT="$2"; shift 2;;
    --work) WORK="$2"; shift 2;;
    --json) JSONF="$2"; shift 2;;
    --check) CHECK=1; shift;;
    -h|--help) sed -n '2,20p' "$0"; exit 0;;
    *) echo "unknown arg $1" >&2; exit 2;;
  esac
done
[ -z "$VERSION" ] && { echo "--version required" >&2; exit 2; }

official_sha() { case "$1" in 0.5.5) echo $OFFICIAL_X64_SHA_055;; 0.5.6) echo $OFFICIAL_X64_SHA_056;; 0.5.7) echo $OFFICIAL_X64_SHA_057;; 0.5.8) echo $OFFICIAL_X64_SHA_058;; *) echo "";; esac; }
tag_commit() { case "$1" in 0.5.5) echo $TAG_055;; 0.5.6) echo $TAG_056;; 0.5.7) echo $TAG_057;; 0.5.8) echo $TAG_058;; *) echo "";; esac; }
prev_version() { case "$1" in 0.5.6) echo 0.5.5;; 0.5.7) echo 0.5.6;; 0.5.8) echo 0.5.7;; *) echo "";; esac; }

T0=$(date +%s)
TSV=""; JSTEPS=""
step() { # step NAME KEY=VALUE...
  local name="$1"; shift; local extra=""
  for kv in "$@"; do extra="$extra $kv"; done
  echo "[bootstrap] step $name:$extra"
}
addstep() { # addstep NAME path [note]
  local name="$1" p="$2" note="${3:-}"
  local sha="" sz=""
  if [ -n "$p" ] && [ -f "$p" ]; then sha=$(sha256sum "$p" | cut -d' ' -f1); sz=$(stat -c%s "$p"); fi
  TSV="${TSV}${name}\t${sha}\t${sz}\t${note}\n"
  JSTEPS="${JSTEPS}{\"step\":\"$name\",\"path\":\"$p\",\"sha256\":\"$sha\",\"size\":\"$sz\",\"note\":\"$note\"},"
}

# --- work dirs ---
WORK="${WORK:-/tmp/ftlc-bootstrap-$VERSION-$$}"
OUT="${OUT:-$WORK/out}"
mkdir -p "$WORK" "$OUT" "$WORK/tree" || exit 2
TREE="$WORK/tree"

# --- 1. source ---
MIRROR=/home/nick/work/ftlc-upstream
if [ -d "$MIRROR/.git" ] && git -C "$MIRROR" rev-parse -q --verify "refs/tags/$VERSION" >/dev/null 2>&1; then
  git -C "$MIRROR" archive "$VERSION" | tar -x -C "$TREE" || { echo "source archive failed" >&2; exit 2; }
  SRC_SRC="git-archive $MIRROR $VERSION"
elif git -C "$MIRROR" rev-parse -q --verify "${VERSION}" >/dev/null 2>&1; then
  git -C "$MIRROR" archive "$VERSION" | tar -x -C "$TREE"
  SRC_SRC="git-archive $MIRROR $VERSION"
else
  curl -sL -m 180 "https://github.com/rysana-os/ftlc/archive/refs/tags/$VERSION.tar.gz" | tar -xz -C "$TREE" --strip-components=1 || { echo "source download failed" >&2; exit 2; }
  SRC_SRC="github tarball $VERSION"
fi
[ -f "$TREE/src/unity.cpp" ] || { echo "source tree missing src/unity.cpp" >&2; exit 2; }
VER_IN_H=$(sed -n 's/.*ftlc_public_version = "\([^"]*\)".*/\1/p' "$TREE/src/version.h")
cd "$TREE" || exit 2
mkdir -p build/gen
FLAGS="-std=c++23 -O3 -Wall -Wextra -Wno-unused-parameter"
GCI="-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward"

# --- 2. seed resolution ---
SEED_KIND=""; SEED_BIN=""; SEED_SRC=""; STAGE0_USED=0; GXX_NOTE=""
resolve_seed() {
  local s="$1"
  if [ "$s" = "auto" ]; then
    local pv; pv=$(prev_version "$VERSION")
    # prefer a local official binary already downloaded, else local built stage2, else download prev release
    for cand in "/mnt/sda2/clangdev/ftlc-${pv}/official/ftlc-x64-linux" "/tmp/t1204/seeds/ftlc-x64-linux-${pv}"; do
      [ -x "$cand" ] && [ -n "$pv" ] && { SEED_BIN="$cand"; SEED_KIND="official-$pv"; SEED_SRC="$cand"; return 0; }
    done
    if [ -n "$pv" ]; then s="download:$pv"; else s="gxx"; fi
  fi
  case "$s" in
    download:*)
      local v="${s#download:}"
      local p="$WORK/seed-$v"
      local want; want=$(official_sha "$v")
      if [ ! -x "$p" ]; then
        curl -sL -m 180 -o "$p" "https://github.com/rysana-os/ftlc/releases/download/$v/ftlc-x64-linux" || return 1
        chmod +x "$p"
      fi
      local got; got=$(sha256sum "$p" | cut -d' ' -f1)
      if [ -n "$want" ] && [ "$got" != "$want" ]; then echo "seed $v checksum mismatch: got $got want $want" >&2; return 1; fi
      SEED_BIN="$p"; SEED_KIND="official-$v"; SEED_SRC="github release $v"; return 0;;
    gxx)
      local gxx gv
      gxx=$(command -v g++ || echo /mnt/sda1/gccdev/install/bin/g++)
      [ -x /mnt/sda1/gccdev/install/bin/g++ ] && gxx=/mnt/sda1/gccdev/install/bin/g++
      gv=$("$gxx" -dumpversion | cut -d. -f1)
      if [ "${gv:-0}" -lt 15 ]; then
        GXX_NOTE="g++ $(command -v $gxx) major=$gv <15: g++ 14.4.0 ICEs on src/unity.cpp (src/front/sema_library.cpp:4285, -O0) — gxx stage0 branch skipped"
        return 1
      fi
      GXX_NOTE="g++ $gv ($gxx) stage0"
      return 2;;
    /*) [ -x "$s" ] && { SEED_BIN="$s"; SEED_KIND="binary"; SEED_SRC="$s"; return 0; } || return 1;;
    *) return 1;;
  esac
}

resolve_seed "$SEED"; RS=$?
if [ $RS -eq 1 ]; then
  echo "[bootstrap] seed resolution failed ($SEED) ${GXX_NOTE:+: $GXX_NOTE}" >&2
  # if gxx was attempted and refused, fall back to download of prev version
  pv=$(prev_version "$VERSION")
  if [ -n "$pv" ]; then resolve_seed "download:$pv" || exit 2; else exit 2; fi
elif [ $RS -eq 2 ]; then
  STAGE0_USED=1
fi

if [ "$STAGE0_USED" = 1 ]; then
  GXX=/mnt/sda1/gccdev/install/bin/g++
  $GXX -std=c++23 -O0 -w -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward -Isrc -Ibuild/gen src/tools/mkembed.cpp -o build/mkembed || exit 2
  build/mkembed src build/gen || exit 2
  $GXX -std=c++23 -O0 -w -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward -Isrc -Ibuild/gen src/tools/mkimage.cpp -o build/mkimage || exit 2
  build/mkimage build/gen/libimage.bin build/gen/libimage_embed.cpp || exit 2
  $GXX -std=c++23 -O0 -w -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage0 || exit 2
  addstep stage0 build/stage0 "$GXX_NOTE"
  STEP1_BIN=build/stage0
  addstep mkembed build/mkembed "by g++"
  addstep mkimage build/mkimage "by g++"
else
  SEED_BIN_RES=$(sha256sum "$SEED_BIN" | cut -d' ' -f1)
  addstep seed "$SEED_BIN" "kind=$SEED_KIND src=$SEED_SRC"
  FTLC_NOCACHE=1 "$SEED_BIN" -std=c++23 -O3 src/tools/mkembed.cpp -o build/mkembed || exit 2
  build/mkembed src build/gen || exit 2
  FTLC_NOCACHE=1 "$SEED_BIN" -std=c++23 -O3 -Isrc -Ibuild/gen src/tools/mkimage.cpp -o build/mkimage || exit 2
  build/mkimage build/gen/libimage.bin build/gen/libimage_embed.cpp || exit 2
  addstep mkembed build/mkembed "by seed"
  addstep mkimage build/mkimage "by seed"
  STEP1_BIN="$SEED_BIN"
fi

# --- 3. stage1 ---
if [ "$STAGE0_USED" = 1 ]; then
  FTLC_NOCACHE=1 build/stage0 $FLAGS -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage1 || exit 2
else
  FTLC_NOCACHE=1 "$SEED_BIN" $FLAGS -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage1 || exit 2
fi
addstep stage1 build/stage1 "by $(basename "$STEP1_BIN")"

# --- 4. rtmemo record ---
mkdir -p build/rtmemo; n=0
for f in src/tools/train/*.c src/tools/train/*.cpp; do for o in -O0 -O3; do n=$((n+1)); mkdir -p build/rtmemo/$n
  (cd build/rtmemo && FTLC_RTMEMO_RECORD="$PWD/$n" FTLC_NOCACHE=1 "$TREE/build/stage1" $o "$TREE/$f" -o /dev/null) >/dev/null 2>&1
done; done
addstep rtmemo-record "" "n=$n"

# --- 5. mkembed --rtmemo + memo ---
build/mkembed --rtmemo build/rtmemo build/gen || exit 2
addstep rtmemo.inc build/gen/rtmemo.inc "mkembed --rtmemo"
MEMO_VAL=$(sha256sum build/gen/rtmemo.inc | cut -c1-64)
MEMO="-DFTLC_RTMEMO_IMAGE=$MEMO_VAL"

# --- 6. stage2 ---
FTLC_NOCACHE=1 build/stage1 $FLAGS $MEMO -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage2 || exit 2
addstep stage2 build/stage2 "memo=$MEMO_VAL"
STAGE2_SHA=$(sha256sum build/stage2 | cut -d' ' -f1)

# --- 7. stage3 + cmp ---
FTLC_NOCACHE=1 build/stage2 $FLAGS $MEMO -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage3 || exit 2
addstep stage3 build/stage3 "by stage2"
if cmp -s build/stage2 build/stage3; then CMP=identical; else CMP=DIFFER; fi

# --- 8. --check against official checksums ---
WANT=$(official_sha "$VERSION")
if [ -z "$WANT" ]; then
  curl -sL -m 40 -o "$WORK/checksums.txt" "https://github.com/rysana-os/ftlc/releases/download/$VERSION/checksums.txt" 2>/dev/null
  WANT=$(awk '/ftlc-x64-linux/{print $1}' "$WORK/checksums.txt" 2>/dev/null | head -1)
fi
CHECK_RESULT=SKIPPED; DIAG=""
if [ $CHECK -eq 1 ]; then
  if [ -z "$WANT" ]; then CHECK_RESULT=NOSHA; DIAG="no official sha for $VERSION";
  elif [ "$STAGE2_SHA" = "$WANT" ]; then CHECK_RESULT=OK;
  else CHECK_RESULT=DIFF; DIAG="stage2 sha != official: got $STAGE2_SHA want $WANT (seed=$SEED_KIND)"; fi
fi

T1=$(date +%s); ELAPSED=$((T1-T0))
# --- 9. outputs ---
cp -f build/stage2 "$OUT/ftlc-$VERSION-stage2" 2>/dev/null
cp -f build/stage1 "$OUT/ftlc-$VERSION-stage1" 2>/dev/null
printf "step\tsha256\tsize\tnote\n" > "$OUT/steps.tsv"
printf "$TSV" >> "$OUT/steps.tsv"
JSTEPS="${JSTEPS%,}"
{
  printf '{\n'
  printf '  "version": "%s",\n' "$VERSION"
  printf '  "version_in_source": "%s",\n' "$VER_IN_H"
  printf '  "source": "%s",\n' "$SRC_SRC"
  printf '  "seed": {"kind": "%s", "path": "%s", "note": "%s"},\n' "$SEED_KIND" "$SEED_BIN" "${GXX_NOTE:-}"
  printf '  "stage2_sha256": "%s",\n' "$STAGE2_SHA"
  printf '  "official_x64_sha256": "%s",\n' "$WANT"
  printf '  "check": "%s",\n' "$CHECK_RESULT"
  printf '  "diagnosis": "%s",\n' "$DIAG"
  printf '  "cmp_stage2_stage3": "%s",\n' "$CMP"
  printf '  "elapsed_seconds": %s,\n' "$ELAPSED"
  printf '  "steps": [%s]\n' "$JSTEPS"
  printf '}\n'
} > "$OUT/result.json"
[ -n "$JSONF" ] && cp -f "$OUT/result.json" "$JSONF"
echo "[bootstrap] version=$VERSION seed=$SEED_KIND stage2_sha=$STAGE2_SHA check=$CHECK_RESULT cmp=$CMP elapsed=${ELAPSED}s"
echo "[bootstrap] result: $OUT/result.json"
exit 0
