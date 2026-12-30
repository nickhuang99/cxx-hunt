# 12-vformat — vformat

**判定：DIFF**

- **规范**：P0645R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/vformat.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：正例 case.cpp（运行时格式串位置索引、locale 重载、6 种错误格式串均抛 format_error）三方 cc=0 run=0 同输出。反例 n12overflow.cpp：`std::vformat("{18446744073709551616}", std::make_format_args(v))` —— 参数索引溢出，[format.string.general]/2 + [format.err.report] 要求 format_error；gcc/clang 抛 format_error（输出 rejected），ftlc 接受并输出 [7] → DIFF。与已报 #1043（vformat accepts overflowing argument indices）同一缺陷，issue-draft.md 建议作为 #1043 的复现补充而非新 issue。
- **FTM/备注**：FTM：__cpp_lib_format ftlc=201907L（known #701 不重报）。源码 src/rt/prelude/format.hpp:848-869：解析 arg-id 时 idx 以 long 累加无溢出检查，溢出回绕后落到 < __n → 与 #1043 同根因（已 OPEN，C++23 报告，-std=c++20 下同样复现）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
