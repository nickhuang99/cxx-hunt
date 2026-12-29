# 03-constexpr-if — 支持

**Feature**: constexpr if statements (FTM)* — P0292R2 — ISO C++17 [stmt.if]/2-3
**Why introduced**: compile-time branch selection inside templates: the discarded statement is not instantiated, so a single generic function can contain type-specific (and invalid-for-other-T) code.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/if.html` ("Constexpr if", since C++17; get_value return-deduction example, ODR-use of undefined extern, outside-template full check). FTM `__cpp_if_constexpr=201606L` (all 3).

## 穿透性用例 (case.cpp)
- cppreference `get_value` return-type deduction from the active branch (int vs int*);
- a discarded branch that would be ill-formed for T=int for T=int* is instantiated (member_or_zero);
- else-if chain classifying type kind/size;
- ODR-use of an UNDEFINED `extern int undefined_var` in the discarded branch (no definition linked);
- `if constexpr` inside a template lambda with a value-dependent condition;
- non-template `if constexpr` over a constant expression (only the taken branch runs).
Negative `neg_discarded_checked.cpp`: outside a template the discarded statement is fully checked (`int* p = i;` in `if constexpr (false)`).

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `b6352427d7273ea517bc474bc6c87ea2` |
| neg_discarded_checked.cpp | 1 | 1 | 1 | all reject (int→int* in discarded statement) |

Stdout (all three): `get_value 5 5 / member_or_zero 4 40 / classify 1 2 / classify2 4 3 / odr_undef 0 / lambda 10 / const_branch 7`.

**Verdict: 支持** — discarded-statement non-instantiation, return deduction, undefined-extern ODR-use, and the outside-template rejection all match.
