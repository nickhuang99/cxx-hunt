# 20-formattable — formattable

**判定：DIFF**

- **规范**：P2286R8 (C++23)；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/formattable.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：标准=c++20：std::formattable 概念是 C++23 实体（P2286R8 [format.formattable]）。case.cpp 在 -std=c++20 下：gcc cc=1（'formattable' is not a member of 'std'）、clang cc=1（no member named 'formattable'），ftlc cc=0 run=0 输出 1 1 → DIFF（C++23 概念泄漏进 -std=c++20）。对照 n20c23.cpp -std=c++23 三方 cc=0 同输出 1 1 0 1。repro_min.cpp、dedup-search.txt、issue-draft.md。
- **FTM/备注**：FTM：__cpp_lib_format ftlc=201907L（known #701）。同类已报：#1365/#1301/#1233（库实体无 std 版本门）；本项是 std::formattable 在 -std=c++20 暴露。相关 #1363（range_formatter 缺 requires 用 formattable）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
