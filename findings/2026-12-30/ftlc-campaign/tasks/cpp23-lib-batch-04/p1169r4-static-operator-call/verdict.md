# p1169r4-static-operator-call — 判定: 支持

**特性**：P1169R4「static operator()」（+ Deduction guides update for static operator()）（C++23）
**为什么引入**：允许 `operator()` 声明为 static（无隐式 this），用于无状态 Function 对象、避免多余对象参数；并更新 std::function 等的推导指引。cppreference `language/static_operator.html`；feature_test `__cpp_static_call_operator 202207L`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`struct S { static int operator()(int x){ return x+1; } };` 与普通 `D` 各自构造 `std::function` 并调用，输出 `2 3`；三方 cc=0、run_rc=0、输出 md5 847cf70929d6844315b21cf24cf1c45b。

FTM 探针：ftlc `__cpp_static_call_operator 202207L` = gcc = clang。
**判定：支持**。
