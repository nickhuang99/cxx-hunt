# 纯 bootstrap 重做计划（nick 2026-12-29 05:2x 指令）— GCC + Clang

## 0. 指令与边界
nick 原话要点：「所有的编译必须使用 bootstrap 方式……完全当做系统没有部署任何编译器……GCC 和 Clang 全部都走一遍。每一代都采用最纯粹的 bootstrap 式编译，最后用最严格的 test 检验……放下所有的工作，从头再做一遍。不要担心时间问题，但不要浪费时间……可以并行去做。查看内核内存和 CPU 核数。」
→ 停掉 cppref / bible-notes / bug 扫描等一切其他工作（已停，仅保留 clang 错位根因回执的归档）。

## 1. 机器条件（05:3x 实测，PM 05:10 数据一致）
- CPU 8 核（nproc=8）、内存 14G total / 13G available、load≈0。
- 磁盘：/mnt/sda1 237G（剩 84G）、/mnt/sda2 326G（剩 260G，本次全部新 build 落此）、/home 458G（剩 226G）。
- 新目录：/mnt/sda2/clangdev/gccdev-bootstrap/{src,build,install,log}（/mnt/sda2 根目录 root:root 不可写，/mnt/sda2/clangdev 是 777 可写）。
- 并行度结论：**不并行满跑**。GCC 与 Clang 串行（先 GCC 后 Clang）；每棵树上 `make -j3`、链接阶段自然降到 -j1/-j2。理由：14G 内存扛不住两棵 C++ 大树并发 -j，且 8 核给一个 -j3 已够。

## 2. 初始 stage1 是谁（官方设计，不可省的最小初始编译器）
- GCC：经典 bootstrap 的 stage1 由系统编译器编（官方 configure --enable-bootstrap 默认；`gcc/configure` 文档：stage1 = stage1 compiler built by the host compiler）。本机 stage1 = `/usr/bin/gcc-11`（Ubuntu 11.4.0）。
- Clang：stage1 由系统 GCC（gcc-11）编 clang；stage2 由 stage1 clang 编，stage3 由 stage2 clang 编（LLVM `AdvancedBuilds.html` CLANG_ENABLE_BOOTSTRAP：stage1 用 host compiler，stage2 用 stage1，bootstrap 时对比两 stage）。Clang 的「纯」还要求运行库自闭环：同一份 23.1.7 源码构建的 libc++/libc++abi/libunwind（LLVM_ENABLE_PROJECTS + LLVM_ENABLE_RUNTIMES，或 LLVM_ENABLE_RUNTIMES=libcxx;libcxxabi;libunwind，`-DCLANG_DEFAULT_CXX_STDLIB=libc++`），不吃系统 libstdc++。
- 2026-12-29 之前的构建（所有既有 clang 版本）都是「单 stage + 系统 libstdc++/gcc-12 头」，故本次是第一次真正的三 stage + libc++ 自闭环。

## 3. 计划（串行，先 GCC）
### A. GCC 14.4.0 纯 bootstrap（新树）
- 源码：/mnt/sda2/clangdev/gccdev-bootstrap/src/gcc-14.4.0（从 /mnt/sda1/gccdev/dl/gcc-14.4.0.tar.xz 解包，1.2G）
- build：/mnt/sda2/clangdev/gccdev-bootstrap/build/gcc-14.4.0
- install：/mnt/sda2/clangdev/gccdev-bootstrap/install/gcc-14.4.0
- configure（不用 --disable-bootstrap，即默认 --enable-bootstrap；与 12-15 已跑过的 14.4 bootstrap 同参）：
  `../../src/gcc-14.4.0/configure --prefix=/mnt/sda2/clangdev/gccdev-bootstrap/install/gcc-14.4.0 --enable-languages=c,c++,lto --disable-multilib --disable-werror --with-system-zlib --disable-nls --disable-libsanitizer --with-mpfr-include=/usr/include --with-mpfr-lib=/usr/lib/x86_64-linux-gnu --with-gmp-include=/usr/include/x86_64-linux-gnu --with-gmp-lib=/usr/lib/x86_64-linux-gnu --with-mpc-include=/usr/include --with-mpc-lib=/usr/lib/x86_64-linux-gnu --without-isl`
- `make -j3`（stage1→stage2→stage3，stage2/3 compare）；随后 `make -k check`（gcc/g++/libstdc++ 三份 .sum 求和 FAIL 数并分类）。
- 预计 1.5–3h 编译 + 3–6h check（参考 12-15 14.4 bootstrap 与 12-22 15.3 bootstrap check 6h02m）。
### B. Clang 23.1.7 三 stage + libc++ 自闭环（. 在新树）
- 源码：/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src（23.1.7，已含 libcxx/libcxxabi/libunwind）→ 也可 copy 到 sda2 下用。
- 三 stage：stage1(clang)→stage2(stage1 的 clang 编，带 libc++ runtime)→stage3(stage2 的 clang 编)；每 stage 跑 check-all（lit + unit，LLVM_BUILD_TESTS=ON）+ python bindings。
- 预计每 stage 1–4h，三 stage 6–12h。

## 4. 记录约定
每一步：原样命令行、开始/结束时间、build 日志路径、.sum 路径、FAIL 数分类，全写进 findings/2026-12-29/ 与 study 目录。

## 5. 实际执行中的偏差（2026-12-29 22:0x 实测）
- Clang 23.1.7 stage1（系统 gcc-11 引导）configure 含 `-DLLVM_ENABLE_RUNTIMES="libcxx;libcxxabi;libunwind"` → ninja 到 4769/5587 时 runtimes 子 configure **失败**：
  `libunwind/src/CMakeLists.txt:95: Compiler doesn't support generation of unwind tables if exception support is disabled. Building libunwind DSO with runtime dependency on C++ ABI library is not supported.`
  （同批 try_compile 多项 Failed：CXX_SUPPORTS_FNO_EXCEPTIONS_FLAG / FNO_RTTI / EHSC / FSTRICT_ALIASING / LINKER_SUPPORTS_COLOR_DIAGNOSTICS；推测是 runtimes 子配置里 gcc try_compile 的 cxx flags 被父配置污染）
- 处置：stage1 先把 `LLVM_ENABLE_RUNTIMES=""`（重配 rc=0），ninja 继续（余 817 目标，unit `gopi-clang23-bs-stage1b` MainPID 3178219）；libcxx/libcxxabi/libunwind 改由 stage1 编出的 clang 在**独立 build 目录**（build/runtimes）单独编（`llvm/runtimes` 或 libcxx 顶层 cmake，`-DCMAKE_CXX_COMPILER=<stage1>/bin/clang++ -DLLVM_ENABLE_RUNTIMES=libcxx;libcxxabi;libunwind`），之后再 stage2（用 stage1 clang 编 clang 本体）→ stage3（用 stage2 clang 编）。
