# 20-common-math-functions — 支持

## 判定
**支持**（主用例三方 cc=0 run=0、输出 md5 2e11af092de4 一致）。

## feature / why
- feature: `std::Common mathematical functions (C++17)`（Common mathematical functions 页）
- paper: P0030R1 (3-arg hypot) + P0226R1（C++17 [sf.cmath]）
- why: C++17 对 <cmath> Common mathematical functions 页的增量：三参数 std::hypot(x,y,z)（P0030R1）与 P0226R1 整族特殊函数；math_errhandling 与 FP 分类宏仍是共享 C 核心。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions/special_functions.html`；
  C++17 声明 double/float/long double 三形态。

## 用例（case.cpp）
Common mathematical functions 页 的 double / float / long double 三形态数值（对照 cppreference 示例与闭式公式）+ 返回类型 `static_assert`。
- 主用例：三参数 std::hypot(3,4,12)=13（double/float/long double 三形态，static_assert 返回类型）、std::remquo(10,3,&q)（q=3，先调用后打印避免求值顺序未指定）、std::fma(2,3,4)=10、isgreater/isnan、以及一个特殊函数 std::cyl_bessel_j(0,1)=0.765198 探针。
- 备注：`std::numbers`（C++20）/`std::format`（C++20）不在 C++17 范围，不用。
- FTM `__cpp_lib_math_special_functions` ftlc 未定义 → known #701，按约束不重报。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 2e11af092de4 |
| clang 23.1.7 | 0 | 0 | 2e11af092de4 |
| ftlc 0.5.5 | 0 | 0 | 2e11af092de4 |

## 结论
支持。三方一致（cc=0 run=0 md5 2e11af092de4）。
