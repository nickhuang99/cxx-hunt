# 05-generic-lambda — 支持

**Feature**: Generic lambda expressions (FTM) — N3649 — ISO C++14 [expr.prim.lambda]
**Why introduced**: allow `auto` parameters in a lambda's parameter list, making the closure's `operator()` a template; FTM `__cpp_generic_lambdas=201304L`.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html` (generic lambdas / `auto` parameters).

## 穿透性用例 (case.cpp)
Generic `add(1,2)`, `add(1.5,2.25)`, `add(std::string,std::string)`, `sz(const auto&)` with trailing return `decltype(c.size())`, variadic `auto...`, `apply(auto&& f, auto&& x)`, forwarding a generic lambda into another lambda, `std::sort` with generic comparator, `for` over sorted array, `pick(auto,auto)`.
Negatives: `neg_arity.cpp` (wrong argument count), `neg_no_member.cpp` (instantiating body for type lacking `.size()`).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `aad31a40fd0cbf2d8d3fe2a89fba3e2b` |
| neg_arity.cpp | 1 | 1 | 1 | all reject |
| neg_no_member.cpp | 1 | 1 | 1 | all reject |

Stdout (all three): `add=3 3.75 ab | sz=3 5 | variadic=3 | apply=21 | caller=8 | twice=10 xx | pick=9` + `sorted=321 sum=6`.

**Verdict: 支持**.
