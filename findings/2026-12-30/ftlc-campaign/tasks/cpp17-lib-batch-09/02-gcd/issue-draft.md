# issue-draft（std::gcd 接受 bool 实参）

## 状态
**DO NOT FILE — known #1046（open），no new issue。**

## 查重 / 命中
`repo:rysana-os/ftlc "gcd bool"` → **#1046**（open）
"C++23: five numeric and charconv APIs accept unsupported argument types"：§1–2 原文描述
`std::gcd(true,false)` / `std::lcm(true,true)` 被 ftlc 接受而 gcc/clang 拒绝，
并点名实现 `src/rt/prelude/algorithm.hpp:859–874`，与 probe_bool.cpp 完全同一根因。
本批 -std=c++17 独立复现，作为 #1046 的 C++17 侧佐证。见 `dedup-search.txt`。

## 最小复现（probe_bool.cpp）
```cpp
#include <numeric>
#include <cstdio>
int main(){ std::printf("%d\n", (int)std::gcd(true, false)); return 0; }
```

## 三方实测（-std=c++17 -O0）
| 编译器 | cc | 结果 |
|---|---|---|
| gcc 16.2.0 | 1 | static assertion failed: std::gcd arguments must not be bool |
| clang 23.1.7 | 1 | static assertion failed due to requirement 'bool(2) == 2' |
| ftlc 0.5.5 | 0 | run=0，输出 `1` |

## 标准依据
ISO C++17 [numeric.ops.gcd]/1（与 [numeric.ops.lcm]/1 同句）：
"If either M or N is not an integer type, or if either is (possibly cv-qualified) bool, the program is ill-formed."
本地 cppreference：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/gcd.html`、`lcm.html`。

## ftlc 根因
`/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/algorithm.hpp:859-874`（snapshot `04df8fc49ed8`）：
`gcd` 模板只做 `decltype(true ? M() : N())`，未加 bool 的 static_assert。
