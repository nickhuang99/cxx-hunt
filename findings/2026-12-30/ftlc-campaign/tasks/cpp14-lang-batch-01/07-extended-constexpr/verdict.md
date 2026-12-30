# 07-extended-constexpr — 支持

**Feature**: Extended constexpr (FTM) — N3652 — ISO C++14 [dcl.constexpr]
**Why introduced**: relax C++11's single-return-expression constexpr body to allow local variables, loops, if/switch, multiple returns, mutation of local state, `constexpr void`, and non-const constexpr member functions; FTM `__cpp_constexpr=201304L`.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/constexpr.html` (C++14 relaxation).

## 穿透性用例 (case.cpp)
`for` loop sum, `while` loop (Collatz steps for 27 = 111), `if`/`switch`, local array sum, constexpr ctor with statements, non-const `constexpr int inc()` mutating the object, `constexpr void noop(int)`; all checked with `static_assert`.
Negatives: `neg_uninit.cpp` (reading an uninitialized local in a constant expression), `neg_non_constexpr.cpp` (calling a non-constexpr function in a constexpr evaluation).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `fcc2e563b6d12e873cd87f84c7739c19` |
| neg_uninit.cpp | 1 | 1 | 1 | all reject |
| neg_non_constexpr.cpp | 1 | 1 | 1 | all reject |

Stdout (all three): `sum_to10=55 collatz27=111 classify=-1 0 1 arrsum=10 p=4 mut=3`.

**Verdict: 支持**.
