# 05-basic_format_context — basic_format_context/format_context/wformat_context

**判定：DIFF**

- **规范**：P0645R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic format context.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：正例 case.cpp（ctx.out()/advance_to() 链式输出、ctx.arg(id)+visit_format_arg 读兄弟实参、类型别名、wformat_context）三方 cc=0 同输出。反例 n05locale.cpp：在 formatter::format 内调用 ctx.locale()（[format.context] 要求 basic_format_context 提供 locale()），gcc/clang cc=0 run=0，ftlc cc=1：error: no member function named 'locale' in 'std::basic_format_context<__ftl_fmt_iter, char>' → DIFF（rejects-valid）。另测 std::is_copy_constructible_v<std::format_context>：gcc/clang=0（复制构造被 delete，[format.context]），ftlc=1。repro_min.cpp、dedup-search.txt、issue-draft.md。
- **FTM/备注**：FTM：__cpp_lib_format ftlc=201907L（known #701）。另：ftlc 的 format_context 可复制（std::is_copy_constructible_v==1，gcc/clang==0），同属 basic_format_context 成员契约缺口；源码 src/rt/prelude/format.hpp:152/162 的 basic_format_context 特化无 locale()、无 deleted copy ctor。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
