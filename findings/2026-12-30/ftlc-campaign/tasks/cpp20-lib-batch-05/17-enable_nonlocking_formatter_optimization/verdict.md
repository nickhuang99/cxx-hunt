# 17-enable_nonlocking_formatter_optimization — enable_nonlocking_formatter_optimization

**判定：拒绝**

- **规范**：C++23 ([format.formatter.locking])；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/enable nonlocking formatter optimization.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（相关条款见下）
- **为什么引入**：见 case.cpp 头注释（每个 case.cpp 首三行写明动机与 cppreference 路径）。
- **用例**：`case.cpp`（穿透性正例：典型用法 + 边界）；反例/边界探针 `n*.cpp`；矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++ 头）：标准=c++20：该变量模板是 C++23 实体（[format.formatter.locking]，cppreference 页标 since C++23），case.cpp 在 -std=c++20 下三方一致拒绝（gcc: 'enable_nonlocking_formatter_optimization' is not a member of 'std'；clang 同；ftlc: use of undeclared identifier）。附 n17c23.cpp 用 -std=c++23 复测：gcc/clang cc=0 输出 nl=1，ftlc 仍 cc=1 use of undeclared identifier → 记为 note（C++23 覆盖缺口，不属本批 -std=c++20 判定的 DIFF）。
- **FTM/备注**：FTM：ftlc -std=c++23 未定义 enable_nonlocking_formatter_optimization（gcc/clang 有，is true for int）；ftlc 的 __cpp_lib_format=201907L（#701）。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-0CbERu
