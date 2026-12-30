# 14-p2865r6-remove-array-comparisons — DIFF (ill-formed array comparisons accepted by ftlc)

**Feature**: Removing deprecated array comparisons — P2865R6 — ISO C++26 [over.built] / [expr.eq]
**Why introduced**: comparing two arrays with `==`, `!=`, `<`… decayed both to pointers and compared addresses — deprecated since C++20, REMOVED in C++26: comparing two arrays is ill-formed; use `std::equal`/`span` or explicit `+a` pointer decay.
**Local sources**: cppreference `language/operator_comparison.html` ("array-to-pointer conversions (until C++26) ... The comparison is deprecated if both lhs and rhs have array type prior to the application of these conversions. (since C++20) (until C++26)"), ISO draft `expr.eq.html`; cppreference `compiler_support/26.html` P2865R6 gcc 15, clang blank (clang 23.1.7 implements via `-Warray-compare-cxx26`).
**FTM**: none.

## 穿透性用例 (case.cpp + neg ×3)
- valid: `int* p = a; a == p` (array + pointer → pointer compare OK) and `+a == +b` (explicit decay) → all three accept, out `1 0` md5 `fa1c53cfad89089136b377113339ff82`.

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same out `1 0` md5 `fa1c53cfad89089136b377113339ff82` |
| min_array_eq.cpp (`a == b`) | 1 | 1 | **0** | gcc: `comparison between two arrays is not allowed in C++26 [-Warray-compare]`; clang: `comparison between two arrays is ill-formed in C++26; to compare array addresses, use unary '+' to decay operands to pointers [-Warray-compare-cxx26]`; **ftlc cc=0** runs rc=0 → DIFF |
| neg_array_ne.cpp (`a != b`) | 1 | 1 | **0** | ftlc cc=0 runs rc=1 |
| neg_array_lt.cpp (`a < b`) | 1 | 1 | **0** | ftlc cc=0 runs rc=1 |

**DIFF**: ftlc still accepts comparing two arrays (via the deprecated C++20 array-to-pointer decay) in `-std=c++26` — P2865R6 requires it to be ill-formed. Minimal: `min_array_eq.cpp` (`int a[2]={1,2}, b[2]={1,2}; int main(){ return a == b; }`).
- dedup: `dedup-search.txt` ("array comparison c++26" total=11 all unrelated, "array == comparison" total=29 all unrelated, "array compare operator" total=0).
**Verdict: DIFF** → `issue-draft.md`, min_array_eq.cpp.
