# 09-projected-adl-proof — DIFF

**Feature**: ADL-proof std::projected — P2538R1
**Why introduced**: P2538R1 makes std::projected ADL-proof: the u-type alias uses qualified iter_value_t/iter_reference_t instead of unqualified names that ADL could hijack with a user function.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/ ; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/projected.html ([projected])

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_projected_constraint.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| min_projected_constraint.cpp | 1/None | 1/None | 0/0 | false |

**FTM**: __cpp_lib_ranges: ftlc=201911L gcc=202406L clang=202106L (no dedicated FTM)

**Verdict: DIFF** — case.cpp: gcc=clang=ftlc cc=0 run=0 "found=3" (md5 0ca5331b4a3c8caa5d3523b4c3c0836f) with an ADL-hazard N::iter_value_t(S) in the value type namespace — positive part agrees. min_projected_constraint.cpp: `std::projected<int*, int>` is rejected by gcc and clang (constraint failure: Proj must model indirectly_regular_unary_invocable<I>) but ftlc cc=0 accepts it ("accepted") -> gcc=clang!=ftlc, ftlc accepts ill-formed. -> DIFF

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
