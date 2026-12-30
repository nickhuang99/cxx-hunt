# N2235 — constexpr（C++11）

## 判定
**支持** —— 三方一致（cc=0 run=0，md5 `6deeff248e4a`，输出 `144 64 576 256 0`）；负例 `neg_nonconstexpr.cpp`（constexpr 变量用非常量 g 初始化）三方都拒（cc=1）。

## 为什么引入（[why]）
允许函数/变量/构造函数用于常量表达式（[dcl.constexpr]），使数组边界、模板实参、static_assert 条件可由普通（inline）代码在编译期算出。

## 用例
- `case.cpp`：`constexpr int sq/cube`、字面类型 `struct P { constexpr ctor; constexpr dot(); }`、`static_assert`、`enum { N = cube(4) }`、`int arr[N]`、`constexpr int k = sq(12); int grid[k];`。
- `neg_nonconstexpr.cpp`：`int g=3; constexpr int bad = g;` → 三方 cc=1。
- ndr 探针 `neg_nonconstexpr_fn.cpp`：gcc cc=0（warning）、clang cc=1、ftlc cc=0（同 gcc）—— NDR 类，不属 ftlc DIFF。
- 外围探针（递归 constexpr gcd/fib 与 double half、constexpr 数组指针与引用、constexpr 成员函数与字面类型对象、constexpr gcd 作模板实参）三方一致。

## FTM（known #701，不重复报）
`__cpp_constexpr`：ftlc 201304L vs gcc 200704L。

## 文献
- `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.constexpr.html`；cppreference `11.html` N2235（gcc 4.6 / clang 3.1）。
