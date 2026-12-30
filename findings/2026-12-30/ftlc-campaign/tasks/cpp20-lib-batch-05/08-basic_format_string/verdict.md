# 08-basic_format_string — basic_format_string/format_string/wformat_string

**判定：DIFF**

- **规范**：P0645R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic format string.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：正例 case.cpp（format_string<int> 由合法字面量构造并 get()、wformat_string、std::format(fs,7)）三方 cc=0 run=0 同输出。反例 n08badspec.cpp：`std::format_string<int> fs("{:s}");` —— [format.fmt.string] 要求 consteval 构造函数校验格式串，gcc/clang cc=1，ftlc cc=0 run=0（构造函数是普通 constexpr、不校验）→ DIFF。与已报 #995 第 2 项（basic_format_string 构造函数非 consteval / 接受运行时格式串）同根因，issue-draft.md 建议作为 #995 补充而非新 issue。
- **FTM/备注**：FTM：__cpp_lib_format ftlc=201907L（known #701 不重报）。源码 src/rt/prelude/format.hpp:899-905 basic_format_string 构造函数是 `constexpr` 而非 `consteval`，且不校验格式串 → 与 #995 第 2 项同根因（已 OPEN）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
