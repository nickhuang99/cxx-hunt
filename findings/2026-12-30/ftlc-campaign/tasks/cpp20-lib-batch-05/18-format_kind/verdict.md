# 18-format_kind — format_kind

**判定：DIFF**

- **规范**：P2286R8 (C++23)；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format kind.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：标准=c++20：std::format_kind / std::range_format 是 C++23 实体（P2286R8 [format.range.fmtkind]，cppreference 页标 since C++23）。case.cpp 在 -std=c++20 下：gcc cc=1（'format_kind' is not a member of 'std'）、clang cc=1（no member named 'format_kind'），ftlc cc=0 run=0 输出 kind=3 → DIFF（C++23 库实体泄漏进 -std=c++20，accepts-ill-formed）。对照 n18c23.cpp -std=c++23 三方 cc=0 同输出 3 1 2。repro_min.cpp、dedup-search.txt、issue-draft.md。
- **FTM/备注**：FTM：__cpp_lib_format ftlc=201907L（known #701）。同类已报：#1365（C++17 接受 C++20 is_clock）、#1301（-std=c++20 接受 C++23 constexpr unique_ptr）、#1233（C++17 接受 C++23 pair(tuple)）——库实体无 std 版本门；本项是其 <format> 实例。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
