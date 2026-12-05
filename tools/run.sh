#!/bin/bash
# gcc 16.2.0 developer-style build+test demo, non-destructive, logged.
set -x
ROOT=/home/nick/workspace/gcc16demo
cd "$ROOT" || exit 1
VER=16.2.0
LOG=$ROOT/build.log
exec > >(tee -a "$LOG") 2>&1

echo "=== [1/7] fetch official release tarball $(date) ==="
[ -f gcc-$VER.tar.xz ] || curl -L --retry 3 -o gcc-$VER.tar.xz \
  https://ftp.gnu.org/gnu/gcc/gcc-$VER/gcc-$VER.tar.xz || exit 11
sha256sum gcc-$VER.tar.xz
ls -l gcc-$VER.tar.xz

echo "=== [2/7] extract $(date) ==="
[ -d gcc-$VER ] || tar -xf gcc-$VER.tar.xz || exit 12
cat gcc-$VER/gcc/BASE-VER
cat gcc-$VER/gcc/DATESTAMP

echo "=== [3/7] download_prerequisites (gmp/mpfr/mpc/isl) $(date) ==="
cd gcc-$VER || exit 13
./contrib/download_prerequisites || exit 14
ls -d gmp mpfr mpc isl 2>/dev/null

echo "=== [4/7] configure $(date) ==="
cd "$ROOT" || exit 15
mkdir -p build
cd build || exit 16
../gcc-$VER/configure \
  --prefix=$ROOT/install \
  --enable-languages=c,c++ \
  --disable-multilib \
  --disable-bootstrap \
  --disable-werror \
  > configure.log 2>&1
rc=$?
echo "configure rc=$rc"
tail -5 configure.log
[ $rc -eq 0 ] || exit 17

echo "=== [5/7] make -j4 $(date) ==="
/usr/bin/time -v make -j4 > make.log 2>&1
rc=$?
echo "make rc=$rc"
tail -3 make.log
[ $rc -eq 0 ] || exit 18

echo "=== [6/7] make install $(date) ==="
make install > install.log 2>&1 || exit 19
$ROOT/install/bin/gcc --version

echo "=== [7/7] DONE $(date) ==="
