# 04-constexpr-chrono — 支持

**Feature**: constexpr for <chrono> — N3469
**Why introduced**: N3469 makes <chrono> constexpr: duration/time_point constructors, arithmetic, comparisons and duration_cast usable in constant expressions so ratios and time points can be compile-time constants.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration.html; /mnt/sda3/diabloforum/cxx-2026-12-02/time.syn.html

## 穿透性用例 (case.cpp)
- duration_cast<milliseconds>(seconds(5)) == 5000, nested unit conversion us, duration+duration, difference, implicit floating duration + ratio conversion, comparisons/equality, unary minus, time_point + duration / time_point - time_point, truncating duration_cast (ratio<1,3> 7 -> 2 s) — all static_asserted; runtime print of six values.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `dee58a51ed253d8a1db261630e390a69` |

Stdout (all three, case.cpp): `5000 2000000 3250 1.5 1 4500`

**Verdict: 支持** — All static_asserts compile and the runtime output is byte-identical on all three (cc=0, run=0, md5 dee58a51). duration/time_point/duration_cast constexpr surface of N3469 fully works on ftlc.

FTM: no __cpp_lib_constexpr_chrono macro exists in C++14 (none of the three defines it); no FTM difference.
