# bible-notes 2026-12-29 — 构建合规性 checklist（长期习惯）+ clang 错位根因精确化

## 一、长期习惯：功能性验证 ≠ 合规性验证（PM 06:1x 采信为长期要求）
每一次自建编译器（GCC / Clang / 任何源码构建）都照此走，不等人挑：

**构建前**：抄官方文档的必选/可选选项表成 checklist：
- LLVM：GettingStarted「Options you can use to configure the build」+ CMake.html 的 `LLVM_ENABLE_*` 全表（LLVM_ENABLE_ASSERTIONS / CMAKE_BUILD_TYPE / LLVM_ENABLE_PROJECTS / LLVM_ENABLE_RUNTIMES / LLVM_BUILD_TESTS / LLVM_INCLUDE_TESTS / LLVM_PARALLEL_LINK_JOBS / LLVM_USE_LINKER / LLVM_LOCAL_RPATH / CLANG_DEFAULT_CXX_STDLIB / LLVM_TARGETS_TO_BUILD / BUILD_SHARED_LIBS）。
- GCC：install/configure 文档（--enable-bootstrap 默认、--disable-multilib、--enable-languages、GMP/MPFR/MPC 指针、--with-system-zlib）。

**逐条填四列**：`我们的值 | 官方原文（URL:行）| 合规否 | 偏差原因（临时补丁还是设计选择）`。

**构建后**：读 `CMakeCache.txt` / `config.log` 逐键 diff checklist 与上一次构建，不看一眼「Build config」就算过。

**两条硬规则（PM 要求，2026-12-29）**：
1. Clang 侧：`LLVM_BUILD_TESTS=ON`（否则 `ninja check-all` 不含 gtest）、`LLVM_ENABLE_RUNTIMES=libcxx;libcxxabi;libunwind` + `CLANG_DEFAULT_CXX_STDLIB=libc++`（自闭环，不吃系统 libstdc++）、**系统 gcc 引导**（不用上一代 clang 引导）、`LLVM_PARALLEL_LINK_JOBS=1`（14G 内存）。
2. GCC 侧：不 `--disable-bootstrap`（默认 `--enable-bootstrap`，stage2/3 compare 自动跑）；不硬塞 `-isystem /usr/include/c++/11` / `-L gcc/11`。

**本次 GCC 14.4.0 新树 configure 已逐键对过**（06:02，/mnt/sda2/clangdev/gccdev-bootstrap/build/gcc-14.4.0/config.log）：
`--prefix=/mnt/sda2/clangdev/gccdev-bootstrap/install/gcc-14.4.0 --enable-languages=c,c++,lto --disable-multilib --disable-werror --with-system-zlib --disable-nls --disable-libsanitizer --with-mpfr-include=/usr/include --with-mpfr-lib=/usr/lib/x86_64-linux-gnu --with-gmp-include=/usr/include/x86_64-linux-gnu --with-gmp-lib=/usr/lib/x86_64-linux-gnu --with-mpc-include=/usr/include --with-mpc-lib=/usr/lib/x86_64-linux-gnu --without-isl` → 无 `-isystem c++/11`、无 `--disable-bootstrap`、`STAGE1_CHECKING=--enable-checking=yes,types`、`BUILD_CONFIG=bootstrap-debug` → 合规。

## 二、clang 诊断位置错位：根因精确化（今天的研究线）
- 最小复现：4 行（`template<class T> void f(T t){}` + `template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}`），clang-23.1.7 `-std=c++20 -fsyntax-only` 报错落在 iostream 的随机行。
- 坏 SLoc 点：`clang/lib/Parse/Parser.cpp:587 Parser::DestroyTemplateIds()`（真正 delete），经 `Parser.cpp:488` 与 `ParseStmt.cpp:81 MaybeDestroyTemplateIds()` 在 lambda 体语句结束时被调；`ParseDecl.cpp:7758` 注释已承认「内层语句结束会销毁」，但 `DelayTemplateIdDestructionRAII` 只用在 `ParseTypeParameter`（ParseTemplate.cpp:659）与 `ParseDecl.cpp:7762` —— 模板实参含 lambda 这条路径没有延迟。
- valgrind：rc=1，Invalid read of size 8 共 11 次，首条 `Sema::GetNameFromUnqualifiedId` ← `Parser::DestroyTemplateIds`；9353 errors / 59 contexts。
- 归属：#221102 / #77698 同族（open）；#230513 只修 NTTP 默认实参且不在 23.1.7（merge 53191d4a39ea 2026-10-10，compare release/23.x behind 13533）。
- 环境无关：9 组 × 3 次 = 27 次全随机错位（env -i / normal / bwrap / LC_ALL=C / CC_INC= / 两种 LD_LIBRARY_PATH / --gcc-toolchain / --gcc-install-dir）。
