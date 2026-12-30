# 07-basic_format_args — basic_format_args/format_args/wformat_args

**判定：DIFF**

- **规范**：P0645R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic format args.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：正例 case.cpp（make_format_args→format_args 转换、get(i) 界内/界外、vformat 用 format_args、wformat_args）三方 cc=0 run=0 同输出。反例 n07defaultctor.cpp：`std::format_args a{};` —— [format.args] 只给 basic_format_args 由 format-arg-store 转换的构造函数，无默认构造；gcc/clang cc=1，ftlc cc=0 run=0 输出 0 → DIFF（accepts ill-formed）。repro_min.cpp、dedup-search.txt、issue-draft.md。
- **FTM/备注**：FTM：__cpp_lib_format ftlc=201907L（known #701 不重报）。源码 src/rt/prelude/format.hpp:795 `template <class Ctx> struct basic_format_args { const __ftl_fmt_arg* __a = nullptr; long __n = 0; ... }` 有隐式默认构造。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
