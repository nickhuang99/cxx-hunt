<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — GCC Internals 手册（目录）与安装/测试页

来源：
- https://gcc.gnu.org/onlinedocs/gccint/index.html
- https://gcc.gnu.org/install/index.html
- https://gcc.gnu.org/testing/
读取时间：2026-12-08

## 1. GCC Internals 手册规模（回答 operator 的"有多少要读"）
短目录列出 **30 个顶层章**，完整目录展开后有数百小节。顶层章：
1 Contributing / 2 Portability / 3 low-level runtime / 4 Front Ends /
5 Source Tree Structure and Build System / 6 Testsuites / 7 Option specification files /
8 Specifying Subprocesses / 9 Passes and Files / 10 poly_int /
11 GENERIC / 12 GIMPLE / 13 Internal Functions / 14 Analysis of GIMPLE tuples /
15 RTL Representation / 16 CFG / 17 Loops / 18 Machine Descriptions /
19 Target Description Macros / 20 Host Configuration / 21 Makefile Fragments /
22 collect2 / 23 Standard Header File Directories / 24 Memory Management and Type Information /
25 Plugins / 26 LTO / 27 Match and Simplify / 28 Static Analyzer /
29 User Experience Guidelines / 30 Parameters

与我的 C++ 前端 bug 直接相关、需要精读的章：
- **11 GENERIC**（尤其 11.3 Types、11.4 Declarations、11.10 C and C++ Trees）
- **12 GIMPLE**
- **5 Source Tree Structure and Build System**（5.3 The gcc Subdirectory、5.3.8 Anatomy of a Language Front End）
- **6 Testsuites**（6.2 Directives used within DejaGnu tests — 我写回归 testcase 要用）
- **9 Passes and Files of the Compiler**（9.1 Parsing pass）

本轮仅读了目录页（内容在 16027 chars 处截断），**各章正文尚未读** → 列入待办。

## 2. Installing GCC（install/index.html，全文读完，2600 chars）
- 最新文档始终在 https://gcc.gnu.org/install/；针对具体 release 的指令随源码附带。
- 安装分 5 步：Prerequisites → Downloading the source → Configuration → Building → Testing(可选) → Final install。
- **GCC 不支持 `make uninstall`**；建议装到独立目录，不用时删整个目录。
- 建议构建前先读 host/target specific notes，并通读 generic installation instructions。
- Last modified 2026-07-21。

## 3. GCC Testing Efforts（testing/，全文读完，3890 chars）
- 跑 testsuite 的指令在 Installing GCC: Testing；testsuite 组织与加测试的说明在 Internals 手册第 6 章及各 testsuite 目录 README。
- 常规测试：多人向 gcc-testresults 邮件列表发结果，回归发 gcc-regression。
- 建议的额外测试：RTL consistency checks（慢一个数量级，但历史上抓到很多 bug）、autobuilder、构建并运行真实应用（Boost/Qt/LAPACK 等 release criteria）、跑 benchmark 报告性能回归。
- Last modified 2026-07-21。

## 待办（文档阅读）
- [ ] gccint 第 11 章 GENERIC 正文（Types/Declarations/C++ Trees）— 与闭包类型/参数类型直接相关
- [ ] gccint 第 6 章 Testsuites 正文（DejaGnu directives）— 写回归 testcase 必需
- [ ] install/testing.html — 实际怎么跑 make check / check-c++-all
- [ ] install/configure.html / build.html — 官方构建方式（对照我/ deepseek 的构建命令）
- [ ] develop.html — 开发阶段（stage1/2/3/4）
- [ ] regression.html — 回归判定标准
