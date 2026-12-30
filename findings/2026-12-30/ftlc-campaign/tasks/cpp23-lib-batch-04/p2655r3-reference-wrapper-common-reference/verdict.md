# p2655r3-reference-wrapper-common-reference — 判定: 支持

**特性**：P2655R3「std::common_reference_t of std::reference_wrapper should be a reference type」（C++23）
**为什么引入**：使 `common_reference_t<int&, reference_wrapper<int>&>` 为 `int&` 而不是值类型 `int`，让 algorithm 接收 reference_wrapper 时不产生意外拷贝。cppreference `utility/functional/reference_wrapper.html` + `common_reference`，[meta.trans.other]，`__cpp_lib_common_reference` 202302L。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`is_same_v<common_reference_t<int&, reference_wrapper<int>&>, int&>=1`、`==int`=0，输出 `1 0`；三方 cc=0、run_rc=0、输出 md5 fa1c53cfad89089136b377113339ff82。

FTM 探针：ftlc **未定义** `__cpp_lib_common_reference_wrapper` 与 `__cpp_lib_common_reference`（gcc/clang=202302L）→ 已知 #701。
**判定：支持**（功能三方一致；宏缺失记 #701）。
