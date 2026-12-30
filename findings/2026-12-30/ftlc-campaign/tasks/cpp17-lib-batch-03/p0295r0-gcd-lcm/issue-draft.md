# issue-draft（P0295R0 std::gcd/std::lcm 接受 bool 参数）

## 状态
**DO NOT FILE —— known #1046（open），no new issue。**

## 查重结论
`repo:rysana-os/ftlc "gcd bool"` → #1046（open，`C++23: five numeric and charconv APIs accept unsupported argument types`）
其 §1–2 描述 `std::gcd(true,false)` / `std::lcm(true,true)` 在 ftlc 被接受、gcc/clang 拒绝，
定位源码 `src/rt/prelude/algorithm.hpp:859–874`，与本次 repro 完全一致。因此不另提 issue，
仅作为 batch-03 的 DIFF 记录与 #1046 的 C++17 侧复现佐证（-std=c++17 同样复现）。

## 最小复现（repro_gcd_bool.cpp）
```cpp
#include <numeric>
#include <cstdio>
int main() {
    std::printf("%d\n", (int)std::gcd(true, false));
    std::printf("%d\n", (int)std::lcm(true, true));
    return 0;
}
```

## 三方实测（-std=c++17 -O0）
| 编译器 | cc | 结果 |
|---|---|---|
| gcc 16.2.0 | 1 | `error: static assertion failed: std::gcd arguments must not be bool` |
| clang 23.1.7 | 1 | `error: static assertion failed due to requirement 'bool(2) == 2': std::gcd arguments must not be bool` |
| ftlc 0.5.5 | 0 | 运行输出 `1` / `1`（静默接受 ill-formed 程序） |

## 标准依据
- C++17 ISO 草案 [numeric.ops.gcd] / [numeric.ops.lcm] 第 1 段：
  "If either M or N is not an integer type, or if either is (possibly cv-qualified) bool, the program is ill-formed."
- cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/gcd.html`（同句原文）
  以及 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/lcm.html`。

## ftlc 根因
`/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/algorithm.hpp:859-874`（snapshot `04df8fc49ed8`）：
```cpp
template <class M, class N> constexpr decltype(true ? M() : N()) gcd(M m, N n) {
  using T = decltype(true ? M() : N());
  T a = m < 0 ? T(-T(m)) : T(m), b = n < 0 ? T(-T(n)) : T(n);
  while (b) { T t = a % b; a = b; b = t; }
  return a;
}
template <class M, class N> constexpr decltype(true ? M() : N()) lcm(M m, N n) { ... }
```
无 `is_integral`/非 bool 的约束或 `static_assert`。附带实测枚举 `std::gcd(E1,E1)` 同样 ftlc=0、gcc=clang=1。

## 版本
ftlc 0.5.5 (x64-linux)，source snapshot `04df8fc49ed8`；`-std=c++17 -O0`。
