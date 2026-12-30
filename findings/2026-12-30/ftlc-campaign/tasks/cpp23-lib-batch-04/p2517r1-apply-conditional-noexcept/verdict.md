# p2517r1-apply-conditional-noexcept — 判定: 支持

**特性**：P2517R1「Add a conditional noexcept specification to std::apply」（C++23）
**为什么引入**：std::apply 原先无 noexcept 说明；P2517R1 补上条件 noexcept，使泛型包装能传播 noexcept 而不必用 trait 探测。cppreference `utility/apply.html`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`noexcept(std::apply(NoThrow{}, tuple<int>))=1`，`noexcept(std::apply(Throw{}, t))=0`，`noexcept(std::apply([]{}(int) noexcept{}, t))=1`；三方 cc=0、run_rc=0、输出 `1 0 1` 逐字节相同（md5 cf18b4c34de244b4ef5db80b5e81b974）。

**判定：支持**（`__cpp_lib_apply 201603L` 三方一致）。
