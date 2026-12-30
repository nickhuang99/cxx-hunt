# 04-p0428r2-template-param-list-generic-lambdas — 支持

**Feature**: template-parameter-list for generic lambdas (FTM)* — P0428R2 — ISO C++20 [expr.prim.lambda]
**Why introduced**: a generic lambda can now declare its own template parameter list (`[]<typename T>(T x)`) so template parameters can be named/explicitly passed and non-type parameters (integral constants) are usable — pre-C++20 only `auto` parameters were allowed.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html (generic lambda / template-parameter-list); FTM __cpp_generic_lambdas (ftlc 201304L vs gcc/clang 201707L — value diff, known #701 class)

## 穿透性用例 (case.cpp)
- []<typename T>(T x), []<int N>(int x) with n.operator()<7>(6), template param deduced from a template class argument Tag<T>, nested generic lambda, static_assert on deduced return type

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `a9199c37308b138e0619df7f3bb3e72b` |

Stdout (all three identical): `l_int=4 l_dbl=3.5\nn=42\npick=8\nnested=42\n`

Negative: neg_unused_param.cpp: explicit template argument list `l.operator()<int>(1)` on a lambda that has no template-parameter-list — rejected by all three (1/1/1).

FTM: __cpp_generic_lambdas: ftlc 201304L vs gcc/clang 201707L (older value → known #701 class, not re-reported)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 a9199c37308b138e0619df7f3bb3e72b); negative cases rejected by all three.