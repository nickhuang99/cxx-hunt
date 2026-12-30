# 02-gcd — DIFF（正例支持；负例 known #1046）

## 判定
**DIFF**（case.cpp 三方一致；probe_bool.cpp 最小复现 → known #1046，no new issue）

## feature / 为什么引入（why）
- feature: `std::gcd`（`<numeric>`）
- paper: P0295R0，ISO [numeric.ops.gcd]
- why: C++17 前标准库没有 gcd；P0295R0 以 `constexpr` 加入 `std::gcd`/`std::lcm`（返回 `common_type_t<M,N>`），
  并要求 `M`/`N` 为整数类型**且不得为 (cv) bool**，否则 ill-formed。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/gcd.html`（同句原文 "If either M or N is not an integer type,
  or if either is (possibly cv-qualified) bool, the program is ill-formed."）

## 用例（case.cpp）
`gcd(12,18)=6`、`gcd(0,5)=5`、`gcd(0,0)=0`、`gcd(-12,18)=6`、`gcd(-7,0)=7`；
`constexpr int g = gcd(24,36)`；返回类型 `common_type`（`gcd(12,18L) -> long`、`gcd(12u,18) -> unsigned`）。
最小复现（DIFF）`probe_bool.cpp`：`std::gcd(true, false)`。

## 三方结果（-std=c++17 -O0）
case.cpp：
| 编译器 | cc | run | stdout md5(12) |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 93bf42fdf29f |
| clang 23.1.7 | 0 | 0 | 93bf42fdf29f |
| ftlc 0.5.5 | 0 | 0 | 93bf42fdf29f |

probe_bool.cpp（最小复现）：
| 编译器 | cc | 结果 |
|---|---|---|
| gcc 16.2.0 | 1 | static assertion failed: std::gcd arguments must not be bool |
| clang 23.1.7 | 1 | static assertion failed due to requirement 'bool(2) == 2' |
| ftlc 0.5.5 | 0 | run=0，输出 `1`（接受 ill-formed 程序） |

## 判定依据
[sf] / [numeric.ops.gcd] 第 1 段：bool 实参 ill-formed；gcc=clang 拒绝，ftlc 接受 → DIFF 候选。
**查重命中 known #1046**（open，"C++23: five numeric and charconv APIs accept unsupported argument types"，
§1–2 逐字描述 `std::gcd(true,false)` / `std::lcm(true,true)` 被 ftlc 接受，定位 `src/rt/prelude/algorithm.hpp:859–874`）
→ **known #1046, no new issue**。查重记录见 `dedup-search.txt`，说明见 `issue-draft.md`。
（同题的 cpp17-lib-batch-03/p0295r0-gcd-lcm 也据此记为 DIFF/no new issue；本批 -std=c++17 独立复现。）
