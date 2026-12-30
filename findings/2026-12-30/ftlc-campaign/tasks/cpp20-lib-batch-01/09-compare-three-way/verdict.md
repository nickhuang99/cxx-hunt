# 09-compare-three-way — DIFF

**Feature**: Library support for operator<=> <compare> (FTM)* — P0768R1
**Why introduced**: P0768R1 adds the <compare> header with the three comparison category types (strong_ordering, weak_ordering, partial_ordering) and the comparison helper machinery used by operator<=>.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/weak_ordering.html

## 穿透性用例
- `case.cpp`: strong_ordering from `1 <=> 2`, weak/partial ordering from floating-point comparisons, `<=>` on std::string; the unordered category for NaN verified.
- `min_partial_to_weak.cpp` (DIFF minimal repro): `std::weak_ordering w = std::partial_ordering::less;` — [cmp.categories] defines NO conversion from partial_ordering to weak/strong (only strong->weak/partial and weak->partial exist), so it is ill-formed; ftlc accepts it (and both ftlc's own is_convertible/is_constructible answer false — mcs self-inconsistent).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| min_partial_to_weak.cpp | 1/None | 1/None | 0/0 | false |

Stdout (case.cpp, all three): `r=-1 w_lt=1 w_type_weak=0 unordered=1 s=1`

**Verdict: DIFF** — see result.txt for exact per-compiler stderr first line + md5s.
