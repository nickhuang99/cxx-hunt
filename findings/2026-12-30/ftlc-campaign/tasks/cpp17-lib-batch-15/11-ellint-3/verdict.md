# 11-ellint-3 — DIFF

## 判定
**DIFF（新候选，rejects-valid）**：主用例数值三方一致，但 C++17 [sf.cmath] 要求的 `float` 形参重载 `ellint_3(float,float,float)` 在 ftlc 缺失——
`std::ellint_3(0.5f, 0.5f, 1.0f)` 被提升成 double 返回，`static_assert(is_same<...,float>)` 在 gcc 16.2.0 / clang 23.1.7 通过、ftlc 0.5.5 失败（cc=1）。
同一缺陷影响 13 个名字（见 batch-result.tsv）；long double `*l` 重载缺失是已知 **#1374**（open），本轮不重报。

## feature / why
- feature: `std::ellint_3`（ellint_3/f/l）
- paper: P0226R1（C++17 [sf.cmath]）
- why: Π(n,k,φ) 出现在球面摆/带特征 n 的引力势，C++17。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/special_functions/ellint_3.html`；
  cppreference 声明 `(1) float ellint_3(...); double ellint_3(...); long double ellint_3(...); (since C++17) (until C++23)`。
- ftlc 源码 `src/rt/prelude/cmath.hpp`：只有 double 形参重载 + 另一个名字的 `ellint_3f`；无 `float` 形参的 `ellint_3` 重载。

## 用例
- case.cpp：ellint_3/f/l 的 double/float 数值 + 返回类型 static_assert（`decltype(ellint_3(...f))` 必须为 float）。
- probe_float.cpp：最小复现 `static_assert(is_same<decltype(std::ellint_3(0.5f, 0.5f, 1.0f)), float>)`。
- probe_long_double.cpp：`std::ellint_3l(0.5L, 0.5L, 1.0L)` 返回 long double（已知 #1374，仅作记录）。

## 三方结果（-std=c++17 -O0，命令见 cmd.txt，输出见 result.txt）
| 编译器 | 主用例 cc/run | 主用例 md5(12) | probe_float | probe_long_double |
|---|---|---|---|---|
| gcc 16.2.0 | 0 / 0 | 211150dbb741 | 0 | 0 |
| clang 23.1.7 | 0 / 0 | 211150dbb741 | 0 | 0 |
| ftlc 0.5.5 | 1 / n/a | - | **1**（static assertion failed: ellint_3(float,float,float) 必须返回 float） | **1**（undeclared `ellint_3l`，#1374） |

主用例 gcc=clang 输出一致（md5 211150dbb741）：数值正确；ftlc 卡在 float 形参重载返回 double（`static assertion failed`）。

## 结论
**DIFF** — issue-draft.md（新候选，查重 0 命中同缺陷）+ dedup-search.txt。
