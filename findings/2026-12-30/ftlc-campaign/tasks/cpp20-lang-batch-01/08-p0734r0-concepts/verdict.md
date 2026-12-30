# 08-p0734r0-concepts — 支持

**Feature**: Concepts (FTM)* — P0734R0 — ISO C++20 [temp.pre], [temp.constr], [temp.constr.atomic], [expr.prim.req]
**Why introduced**: concepts let template authors name semantic requirements (Integral, Signed, requires-expressions) and get readable diagnostics; constrained overloads are ordered by subsumption so a more-constrained overload wins cleanly.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/constraints.html / basic_concepts.html; FTM __cpp_concepts (ftlc 201907L vs gcc/clang 202002L — known #701)

## 穿透性用例 (case.cpp)
- concept Integral is a std::is_integral_v<T>; Signed = Integral && is_signed_v; constrained template params `<Signed T> half(T)`, `requires Integral<T> && Signed<T> quarter(T)`; overload subsumption pick(Signed) vs pick(Integral); static_asserts and requires-expressions

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `58daeea7589c1c728de6f683c6393969` |

Stdout (all three identical): `half=-5 quarter=-2 pick=0 picku=3\nok\n`

Negative: neg_constraint_fail.cpp (unsatisfied concept) and neg_subsumption.cpp (two incomparable concepts → ambiguous) — rejected by all three (1/1/1).

FTM: __cpp_concepts: ftlc 201907L vs gcc/clang 202002L (P2493R0 value; known #701 class, not re-reported)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 58daeea7589c1c728de6f683c6393969); negative cases rejected by all three.