# N1984 — auto（C++11）

## 判定
**支持** —— 三方一致（cc=0 run=0，md5 `0d99a2ab2194`，输出 `7 3 42 0`）。

## 为什么引入（[why]）
`auto` 从初始化器推导变量类型，去掉冗长的 iterator/类型拼写；[dcl.spec.auto]。

## 用例
- `case.cpp`：`auto it = v.begin()`、范围 for、`const auto`、`auto&` 绑定、`auto f() -> int` 尾置返回、模板 `auto twice(T)->T`，并用 `static_assert(is_same<decltype(...)>)` 验证推导类型。
- 负例（外围探针）：`auto x;` 三方都拒（cc=1）；`auto x{1,2}` 的 C++17 DR 语义不在本 feature。

## 实测（-std=c++11 -O0）
gcc / clang / ftlc 均 cc=0 run=0 md5 0d99a2ab2194。

## 文献
- `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.spec.auto.html`；cppreference `11.html` N1984（gcc 4.4 / clang Yes）。
