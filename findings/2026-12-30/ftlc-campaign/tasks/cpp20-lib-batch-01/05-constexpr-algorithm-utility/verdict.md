# 05-constexpr-algorithm-utility — 支持

**Feature**: constexpr for <algorithm> and <utility> (FTM)* — P0202R3
**Why introduced**: P0202R3 marks the <algorithm> and <utility> algorithms constexpr so sorting/searching/clamping can be done at compile time (e.g. in constexpr tables).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/20.html

## 穿透性用例
- `case.cpp`: constexpr function doing std::sort, std::swap, std::min_element, std::count_if and std::max on a std::pair array, evaluated BOTH at compile time (constexpr int) and at run time; the two values must agree.

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `constexpr=516 runtime=516`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
