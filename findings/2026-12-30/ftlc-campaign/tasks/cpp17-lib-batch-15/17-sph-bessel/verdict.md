# 17-sph-bessel — 支持

## 判定
**支持**（主用例三方 cc=0 run=0、输出 md5 af2fe35d3a35 一致）。

## feature / why
- feature: `std::sph_bessel`（sph_bessel/f/l）
- paper: P0226R1（C++17 [sf.cmath]）
- why: j_n(x) 是球面波动方程的正则径向解，C++17 标准化。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions/sph_bessel.html`；
  C++17 声明 double/float/long double 三形态。

## 用例（case.cpp）
sph_bessel/f/l 的 double / float / long double 三形态数值（对照 cppreference 示例与闭式公式）+ 返回类型 `static_assert`。
- long double: sph_bessell 由 __FTL_BS2/__FTL_BSN 宏提供（cmath.hpp:762-779），静态断言返回 long double 通过。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | af2fe35d3a35 |
| clang 23.1.7 | 0 | 0 | af2fe35d3a35 |
| ftlc 0.5.5 | 0 | 0 | af2fe35d3a35 |

## 结论
支持。三方一致（cc=0 run=0 md5 af2fe35d3a35）。
