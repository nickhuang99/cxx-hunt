<!-- doc-class: normative -->
# 12-23 笔记 04：GCC 11.4.0 from-scratch 3-stage bootstrap 完成（Comparison successful）+ 安装验证

- 源码：/mnt/sda1/gccdev/gccs/gcc-11.4.0（来自 /mnt/sda1/gccdev/dl/gcc-11.4.0.tar.xz，79,837,032 B，sha256 3f2db222b007e8a4a23cd5ba56726ef08e8b1f1eb2055ee72c1402cea73a8dd9，mirrors.kernel.org；gcc.gnu.org 被 Anubis 拦）
- 配置：与 14.4/15.3 同口径 —— `--prefix=/mnt/sda1/gccdev/gccs-install/11.4.0-bootstrap --disable-multilib --disable-werror --with-system-zlib --disable-nls --disable-libsanitizer --with-{mpfr,gmp,mpc}-include/lib=/usr/include,/usr/lib/x86_64-linux-gnu --without-isl --enable-languages=c,c++,lto`（用系统 gmp/mpfr/mpc 头，未跑 download_prerequisites）
- 构建：unit `gopi-gcc114-bootstrap`（systemd-run --user，make -j4），START 2026-12-23T08:40:07 CST → MAKE_RC=0 at 10:12:20 CST（1h32m）
- build.log 17412 行含 `Comparison successful.`；stage_current=stage3（stage2 vs stage3 比较通过）
- 安装：unit `gopi-gcc114-install`（make install），INSTALL_RC=0 at 10:16:04；`11.4.0-bootstrap/bin/g++ --version` → `g++ (GCC) 11.4.0`；实测 `-std=c++20` 编译 vector 语法 OK、运行 rc=42
- 顶层全量 check：unit `gopi-gcc114-bootstrap-check`（make -j4 -k check，LD_LIBRARY_PATH=.../11.4.0-bootstrap/lib64），10:17:14 CST 起，跨夜，数字待出。

## Not Done
- 三份 .sum 的 # of 汇总行 + FAIL 集对照系统 g++-11.4.0 尚未出（check 正在跑）。
