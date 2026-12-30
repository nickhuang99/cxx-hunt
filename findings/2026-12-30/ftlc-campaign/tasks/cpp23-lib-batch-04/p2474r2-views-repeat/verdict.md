# p2474r2-views-repeat — 判定: 支持

**特性**：P2474R2「views::repeat」（C++23）
**为什么引入**：新增 `std::views::repeat(value, bound)`（有界 repeat_view：元素可复制/可移动，sized_range）与 `views::repeat(value)`（无限）；用于生成与任意长度序列 zip/取值，补上 views::iota 不能重复同一值的空缺。cppreference `ranges/repeat_view.html`, `feature_test.html` `__cpp_lib_ranges_repeat 202207L P2474R2`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`views::repeat(7,3)` sized_range=1、size()=3、迭代 `777`；`views::repeat(std::string("ab"),2)` 迭代 `abab`；三方 cc=0、run_rc=0、输出 `1 3 777abab` 逐字节相同（md5 1f13dfdbcf28ba03a6f8518a0ecb51ba）。

**边界 bound_neg_bound.cpp**（`views::repeat(7,-1)`，违反 [range.repeat.view] 前置条件 `bound >= 0`，UB）：gcc/clang 因 libstdc++ 调试 assert `__bound >= 0` 以 rc=134 abort，ftlc rc=0 退出 —— 前置条件违例属 UB，不构成合规差异，仅记录。
FTM 探针：ftlc/gcc/clang 均 `__cpp_lib_ranges_repeat 202207L`。
**判定：支持**。
