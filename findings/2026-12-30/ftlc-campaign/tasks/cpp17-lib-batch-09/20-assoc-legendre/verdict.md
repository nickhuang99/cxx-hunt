# 20-assoc-legendre — DIFF（double/float 支持；long double 重载缺失）

## 判定
**DIFF**（case.cpp 三方一致；probe_long_double.cpp：gcc=clang 接受而 ftlc 拒绝合法 C++17 → rejects-valid，同一根因见 19 目录）

## feature / 为什么引入（why）
- feature: `std::assoc_legendre` / `std::assoc_legendref` / `std::assoc_legendrel`（`<cmath>`）
- paper: P0226R1，ISO [sf.cmath]
- why: 关联 Legendre 函数 P_l^m(x)（l,m,x）从 TR 29124 纳入 C++17 `<cmath>`，double/float/long double 三形态。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions/assoc_legendre.html`

## 用例
- case.cpp（正例）：`assoc_legendre(2,1,0.5)=1.299038`、`(0,0,0.5)=1`、`(1,1,0.5)=0.866025`；
  `assoc_legendref(1,1,0.5f)`；返回类型 double / float static_assert。
- probe_long_double.cpp（最小复现，DIFF）：`std::assoc_legendrel(1, 1, 0.5L)`。

## 三方结果（-std=c++17 -O0，见 result.txt / cmd.txt）
case.cpp：gcc cc=0 run=0 md5 a5777bd377e5；clang 同；ftlc 同。
probe_long_double.cpp：
| 编译器 | cc | 结果 |
|---|---|---|
| gcc 16.2.0 | 0 | run=0，输出 `0.8660` (md5 f0b7a3347cf8) |
| clang 23.1.7 | 0 | run=0，同一输出 |
| ftlc 0.5.5 | **1** | `error: use of undeclared identifier 'assoc_legendrel'` |

## 判定依据
同 19-assoc-laguerre：[sf.cmath] 要求 long double 形态 `assoc_legendrel`；ftlc 只提供
`src/rt/prelude/cmath.hpp:178` `assoc_legendre(unsigned,unsigned,double)` 与 `:336` `assoc_legendref`，
无 `assoc_legendrel`（也不存在可接管 long double 实参的重载）。查重 0 命中（dedup-search.txt），
与 19 同根因，可在同一 issue 内合并列出 15 个缺失的 `*l` 重载。
