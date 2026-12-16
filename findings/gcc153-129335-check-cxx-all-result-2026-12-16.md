<!-- doc-class: normative -->
# GCC 15.3.0（干净 tarball + 只打 PR129335 patch）bootstrap + check-c++-all 最终结果

- 运行：systemd user unit `gopi-gcc153-checkcxxall`，2026-12-16 11:45:21 → 17:53:51 CST（约 6h08m）
- 源码：干净 gcc-15.3.0 tarball 解包 `/mnt/sda1/gccdev/gccs/gcc-15.3.0-clean/` + 只打 129335 官方 patch（pt.cc 4 hunk + 测试 class-deduction-inherited11.C），**无**本地 aggr_printing_guard 等改动
- 构建：`configure`（--enable-languages=c,c++,lto --disable-multilib --disable-werror --with-system-zlib --disable-nls --disable-libsanitizer --without-isl，同 15.3.0-bootstrap 的 flags）→ `make -j4`；**stage3 + Comparing stages 2 and 3 → Comparison successful**（build.log 一行命中）
- 测试：`make -C gcc check-c++-all`（实测 `gcc/cp/Make-lang.in:282` = `RUNTESTFLAGS="--stds=98,11,14,17,20,23,impcx" check-g++`）

## 最终数字（gcc/testsuite/g++/g++.sum，2026-12-16 17:53，42,022,478 B）

```
		=== g++ Summary ===
# of expected passes		482961
# of unexpected failures	1
# of expected failures		4880
# of unresolved testcases	2
# of unsupported tests		16210
```

grep -c 逐行：PASS 482961 / XFAIL 4880 / UNSUPPORTED 16210 / **FAIL 1** / XPASS 0 / UNRESOLVED 2

- 唯一 FAIL：`g++.dg/guality/pr55665.C -O2 -flto -fno-use-linker-plugin -flto-partition=none line 23 p == 40`
  —— 15.3.0 上次 check-c++ 全量同一条 FAIL（guality LTO 调试信息环境性，非语义）；14.4 的 g++ 套件也同一条。
- 2 UNRESOLVED：`g++.dg/vect/pr36648.cc -std=c++26 -fimplicit-constexpr` 的 2 条 scan-tree-dump（dump 文件不存在）。
  本机复核：未修 g++ 14.4/15.3/16.2 用同一组 flags 对该测试均 rc=0 但同样**不产生 .vect dump** → 与本 patch 无关
  （`-fimplicit-constexpr` 在 -O2 -S 下不产 vect dump，环境/测试自身行为）。
- 新测试 `g++.dg/cpp23/class-deduction-inherited11.C`：-std=c++23 与 -std=c++26 -fimplicit-constexpr 两档 PASS。
- cpp23 子集：PASS 6874 / FAIL 0（本全量档的 cpp23 行）。
- 摘要证据：`evidence/gcc153-checkcxxall-129335-summary.txt`（40 行，含 verbatim 汇总 + 逐条 FAIL/UNRESOLVED + grep 计数）

## 对 129335 回帖的意义

作者原帖仅写 "Bootstrapped and regtested on x86_64-pc-linux-gnu" 而无数字。本结果给出：
自建 GCC 15.3.0（x86_64-pc-linux-gnu）bootstrap 成功（stage3 + Comparison successful）+
check-c++-all（`--stds=98,11,14,17,20,23,impcx`）**482961 PASS / 1 FAIL（已知 guality pr55665 LTO 环境性）/ 2 UNRESOLVED（pr36648 未修版同样）/ 16210 UNSUPPORTED**。
