# p2674r1-is-implicit-lifetime — 判定: 支持

**特性**：P2674R1「std::is_implicit_lifetime」（C++23）
**为什么引入**：把 C++20 的 implicit-lifetime 概念（标量、隐式生存期类、聚合/有平凡构造函数或析构、数组等）机关化为 `std::is_implicit_lifetime<T>`，供 start_lifetime_as 等库特性做约束。cppreference `types/is_implicit_lifetime.html`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`int[4]`、`int[3][4]`、枚举、聚合、联合 → 1；用户声明的非平凡构造函数/析构类 → 0；输出 `1111110`（7 个问号项中 6 个 1）；三方 cc=0、run_rc=0、输出 md5 073df99059a214e288ee3e89390a6624。

FTM 探针：ftlc **未定义** `__cpp_lib_is_implicit_lifetime`（gcc/clang=202302L）→ 已知 #701。
**判定：支持**（功能三方一致；宏缺失记 #701）。
