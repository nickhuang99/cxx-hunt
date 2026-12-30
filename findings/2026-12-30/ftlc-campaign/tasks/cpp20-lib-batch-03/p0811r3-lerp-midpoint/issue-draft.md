# issue-draft · P0811R3 — ftlc accepts ill-formed static_assert on std::midpoint(1, 2.0) (dup of #410 family)

**Status**: DUPLICATE of existing open issue **#410** ("Some errors in a `static_assert` condition are ignored, so a false `static_assert` can pass"); **do NOT file a new issue** — record as dup reference.

## Minimal repro (neg_midpoint_mixed.cpp)
```cpp
#include <numeric>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::midpoint(1, 2.0)), double>); // ISO [numeric.ops.midpoint]: midpoint(T,T), same T only
int main() {}
```

## Observed (`-std=c++20 -O0`)
| compiler | compile rc | note |
|---|---|---|
| gcc 16.2.0 | 1 | `no matching function for call to 'midpoint(int, double)'` |
| clang 23.1.7 | 1 | `no matching function for call to 'midpoint'` |
| ftlc 0.5.5 | 0 | no diagnostic; the static_assert is silently skipped |

`decltype(std::midpoint(1, 2.0))` used outside static_assert IS rejected by ftlc (`error: no matching function for call to 'midpoint(int, double)'`), so the gap is the static_assert path: an unevaluable/failing static_assert whose operand is ill-formed is not reported.

## Root family
- #410: "Some errors in a static_assert condition are ignored, so a false static_assert can pass" — same root (static_assert diagnostics dropped).
- Our own tracker: #1223 (constexpr non-literal local accepted), #888/#925 (incomplete evaluation becomes a warning).
- `warning: static assertion not checked: FTLC cannot evaluate ... -Wstatic-assert-unchecked` observed on other unevaluable static_asserts (e.g. q4 template sizeof; see dedup).

## Conclusion
Not a new P0811R3 library bug: the positive P0811R3 case passes three-way. Record as duplicate of #410; no new issue.
