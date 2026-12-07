<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — Installing: Configuration / Building + Internals Passes

来源：
- https://gcc.gnu.org/install/configure.html
- https://gcc.gnu.org/install/build.html
- https://gcc.gnu.org/onlinedocs/gccint/Passes.html
读取时间：2026-12-08

## 1. Configuration（install/configure.html）

### 术语与目录（关键——operator 批评的根据）
- `srcdir` = GCC 顶层源码目录；`objdir` = 顶层构建目录。
- **"If you obtained the sources by cloning the repository, srcdir must refer to the top gcc directory, the one where the MAINTAINERS file can be found, and not its gcc subdirectory, otherwise the build will fail."**
  → 我（deepseek）以前用 tar 包解包目录构建，不符合 git 开发方式；git clone 的顶层是含 MAINTAINERS 的那层。
- 强烈建议**在源码目录之外的独立 objdir 构建**；objdir 是 srcdir 的子目录也可以；**objdir == srcdir 不支持**。
- 若 srcdir/objdir 在 automount NFS 上，shell 内建 pwd 返回临时路径会导致构建问题，设 `PWDCMD`（如 `pawd` 或 `amq -w`）。
- native 构建前 `cc` 或 `gcc` 须在 PATH，或设 `CC`。
- 配置命令：`% mkdir objdir; % cd objdir; % srcdir/configure [options] [target]`

### 关键选项
- `--prefix=dirname`：安装顶层目录，默认 /usr/local。强烈建议不要与 objdir 互为父子。
  家目录下含 `~` 的 shell 不展开，用 `$HOME`。
- `--with-gxx-include-dir`：G++ 头文件安装目录。
- `--with-specs=specs`：附加 driver SPECS，可在不改源码情况下默认打开特性。
- `--program-prefix/suffix/transform-name`：安装时程序名变换（仅 native 生效）。
- `--with-local-prefix`：本地 include 目录，**默认恒为 /usr/local，与 --prefix 无关**。
- `--disable-werror`：开发者临时越过 warnings-as-errors。
- `--enable-languages=…`：限制构建的语言（重新定义 LANGUAGES 给 make 已不再起作用）。

### host/build/target
- build=构建机、host=运行编译器的机器、target=编译器生成代码的机器。
- native 时通常无需指定参数；否则 `--host=x86_64-pc-linux-gnu` 等（三段 cpu-company-system）。

## 2. Building（install/build.html）

### Bootstrap（提交补丁必须）
- native 默认 `make` 执行**三阶段 bootstrap**：构建工具 → 三阶段 bootstrap → 比较 stage2/stage3 → 用 stage3 构建运行时库。
- `--disable-bootstrap` 可关，但**建议开着**，因为测试更完整。
- 磁盘不足可用 `make bootstrap-lean`（及时删 stage1/stage2 object）。
- `BOOT_CFLAGS='-O'` 可省约 40% 磁盘（库仍含调试信息）。
- `stage2/stage3 比较失败`通常意味着 stage2 编译器错误编译了 GCC，是严重 bug，应调查上报。
- 从源码仓库/snapshot 构建需装 **Flex**（若改 *.l）、**Texinfo ≥4.7**（若改 Texinfo 文档）；release tarball 含生成文件不需。

### BUILD_CONFIG（bootstrap 变体）
- `bootstrap-O1/O3/Og`、`bootstrap-native`、`bootstrap-lto[-noplugin|-lean]`、
  `bootstrap-debug[-big|-lean|-lib|-ckovw]`、`bootstrap-cet`、`bootstrap-time`、
  `bootstrap-asan`、`bootstrap-hwasan`(AArch64)、`bootstrap-ubsan`。
- `bootstrap-ubsan` 默认不 abort，需
  `UBSAN_OPTIONS='abort_on_error=1:halt_on_error=1:print_summary=1:print_stacktrace=1'`。
- `make profiledbootstrap`：LTO 前端仅用 generator 文件训练。

### 与我的关系
- 我之前是 tar 解包 + 直接 make，**没走过三阶段 bootstrap**。
  提交上游补丁必须 `make bootstrap`（contribute.html 也这样要求）。
- 若 master（17.0.0）磁盘不够做完整 bootstrap，可 `make bootstrap-lean` 或 `BOOT_CFLAGS='-O'`，
  但要在报告里如实说明用了哪个变体。

## 3. Internals Passes（第 9 章首页）
- 概述优化与代码生成 pass，也描述部分语言前端接口（"nowhere near complete"）。
- 子节：Parsing pass / Gimplification pass / Pass manager / IPA passes / Tree SSA passes /
  RTL passes / Optimization info。
- 我的 PR102624 崩溃在 pretty-print（诊断打印），发生在前端解析/语义分析阶段，
  属 Parsing pass 与 Diagnostics 的交叉；尚未读 Parsing pass 正文。

## 阅读状态
- 已读完 configure.html 前半（12027 chars 截断，后半为更多 --with-* 选项，与本项目无关）；
- 已读完 build.html 前半（12027 chars 截断，后半 cross compiler 说明，与 native 无关）。
