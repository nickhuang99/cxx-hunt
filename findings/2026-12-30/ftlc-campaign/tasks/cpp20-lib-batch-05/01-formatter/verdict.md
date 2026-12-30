# 01-formatter — formatter

**判定：DIFF**

- **规范**：P0645R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/formatter.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：正例 case.cpp 三方 cc=0 run=0 同输出（md5 见 result.txt）；反例 n01disabled.cpp：未启用任何 std::formatter 特化的类型，其主模板必须是「disabled specialization」，is_default_constructible/copy_constructible/move_constructible/copy_assignable/move_assignable 全为 false（gcc/clang 输出 dc=0 cc=0 mc=0 ca=0 ma=0）；ftlc 全部为 1（dc=1 cc=1 mc=1 ca=1 ma=1）→ DIFF。repro_min.cpp、dedup-search.txt、issue-draft.md。
- **FTM/备注**：FTM：__cpp_lib_format ftlc=201907L vs gcc/clang=202304L（known #701，不重报）。ftlc disabled formatter 缺失是实现层缺陷（src/rt/prelude/format.hpp:418 主模板带全部字段并隐式可构造），与 #1263（format() 非 const 的 formatter 被接受）同属 formatter 约束/requirements 家族，但表现不同（trait 全为 true vs format() 非 const），建议单独报。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
