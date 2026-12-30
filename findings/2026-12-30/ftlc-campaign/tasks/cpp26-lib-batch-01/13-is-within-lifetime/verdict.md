# 13-is-within-lifetime — 拒绝

**Feature**: std::is_within_lifetime (FTM)* — P2641R4
**Why introduced**: P2641R4 adds std::is_within_lifetime(T*) constexpr to ask in a constant expression whether a pointer points to an object within its lifetime (for union active-member checks).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_within_lifetime.html

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 1/None | 1/None | 1/None | false |

**FTM**: __cpp_lib_is_within_lifetime: ftlc/gcc/clang all undefined

**Verdict: 拒绝** — case.cpp (static_assert on constexpr union) and a runtime variant: all three reject cc=1 — gcc "'is_within_lifetime' is not a member of 'std'", clang "no member named 'is_within_lifetime'", ftlc "use of undeclared identifier 'is_within_lifetime'". None implements P2641R4. -> 拒绝 (three-way consistent).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
