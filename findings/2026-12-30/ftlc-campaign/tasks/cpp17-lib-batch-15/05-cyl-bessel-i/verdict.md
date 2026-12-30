# 05-cyl-bessel-i — 支持

## 判定
**支持**（主用例三方 cc=0 run=0、输出 md5 bc5ac2d80ddc 一致）。

## feature / why
- feature: `std::cyl_bessel_i`（cyl_bessel_i/f/l）
- paper: P0226R1（C++17 [sf.cmath]）
- why: I_ν 是修正 Bessel 方程的解（热传导/扩散/等离子体），C++17 标准化。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions/cyl_bessel_i.html`；
  C++17 声明 double/float/long double 三形态。

## 用例（case.cpp）
cyl_bessel_i/f/l 的 double / float / long double 三形态数值（对照 cppreference 示例与闭式公式）+ 返回类型 `static_assert`。
- long double: cyl_bessel_il 由 __FTL_BS2/__FTL_BSN 宏提供（cmath.hpp:762-779），静态断言返回 long double 通过。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | bc5ac2d80ddc |
| clang 23.1.7 | 0 | 0 | bc5ac2d80ddc |
| ftlc 0.5.5 | 0 | 0 | bc5ac2d80ddc |

## 结论
支持。三方一致（cc=0 run=0 md5 bc5ac2d80ddc）。
