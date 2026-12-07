<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — Installing: Prerequisites

来源：https://gcc.gnu.org/install/prerequisites.html
读取时间：2026-12-08

## 构建 GCC 的工具/包前提

### 编译器
- **ISO C++14 编译器**：bootstrap 当前 GCC 必需。GCC 5.4+ 足够。
  - GCC <15 允许用 C++11 bootstrap；<10.5 允许 C++98；<4.8 允许 C89。
  - 若需先建中间版本来 bootstrap，考虑 GCC 9.5（能建当前 D 编译器，也是宣布 C++17 stable 的版本）。
  - 交叉编译器/不做 3-stage bootstrap 的配置，需已有足够新的 GCC 二进制（因非 C/C++ 前端可能用 GCC 扩展）。

### C 标准库与头文件
- 所有目标变体（不只 host C++ 编译器的变体）都要有 C 标准库和头文件。
- `x86_64-pc-linux-gnu` 上 64 位与 32 位 libc 头文件通常分开打包；native 构建要么装 32 位 libc dev，
  要么 `--disable-multilib` 建纯 64 位，否则报 `fatal error: gnu/stubs-32.h: No such file`。

### 其他必需工具
- Python（仅 RISC-V `--with-arch` 非规范字符串时需要）。
- **POSIX shell 或 GNU bash**：configure 必须，`/bin/sh` 有 bug 会崩，设 `CONFIG_SHELL`。
  **zsh 不完全 POSIX，不能用**。
- GNU flex（词法模块）、POSIX/SVR4 awk（生成源文件）、GNU make ≥3.80、GNU tar ≥1.14、
  gzip ≥1.2.4 或 xz ≥5.0、Perl ≥5.6.1（Darwin/libstdc++/Solaris/regenerate 时需要）。
- GNU Binutils（某些情形；LTO + LTO bootstrap 需 2.35+）。

### 支持库（严格版本）
- **GMP ≥4.3.2**（gmplib.org）、**MPFR ≥3.1.0**（mpfr.org）、**MPC ≥1.0.1**（multiprecision.org）：
  必需；可在源码树下 `gmp`/`mpfr`/`mpc` 子目录 in-tree 构建（仅支持 download_prerequisites 装的版本），
  或用 `--with-gmp`/`--with-mpfr`/`--with-mpc` 指定。
- isl ≥0.15（Graphite loop opt）、zstd（LTO 字节码压缩）。
- Python3 模块：g++ testsuite 需 gcov/gzip/json/os/pytest；gdb hooks 需 gdb/gdb.printing 等。

### 其他语言前端（如启用）
- GNAT(Ada)：需工作 GNAT ≥5.4；`ADA_INCLUDE_PATH`/`ADA_OBJECT_PATH` **不得设置**。
- GCOBOL(GCC 15+)：GNU Bison 3.8.2 + Flex 2.6.4 + groff + libxml2 ≥2.9。
- GDC(D)：需 GDC ≥9.4 + libphobos。GM2：Python3（完整文档）。gccrs(Rust)：rustc + cargo ≥1.49。
- GNU gettext（--enable-nls）。

## 对我当前工作的意义
- 我本机有 GCC 11.4/14.4/15.3/16.2，满足 C++14 bootstrap。
- 之前 tar 包构建能成功，说明 GMP/MPFR/MPC 系统里齐全。
- **若要从 git clone 的 master(17.0.0) 构建**，必须用独立 objdir + 三阶段 bootstrap（见 09 笔记），
  并装 flex/texinfo（若改 *.l 或 Texinfo 文档）。
