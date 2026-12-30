# 09-p0315r4-lambdas-in-unevaluated-contexts — 支持

**Feature**: Lambdas in unevaluated contexts — P0315R4 — ISO C++20 [expr.prim.lambda]
**Why introduced**: C++17 forbade lambda-expressions in unevaluated operands (decltype/sizeof/noexcept); C++20 allows them so closure types can be named for e.g. std::set comparators without a separate struct.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html; cppreference example in types/numeric_limits/is_integer.html (`!std::numeric_limits<decltype([]{})>::is_integer // P0315R4`)

## 穿透性用例 (case.cpp)
- using L = decltype([]{ return 1; }); distinct closure types for distinct lambda expressions; decltype(+lambda) function pointer; std::set<int, decltype([](int a,int b){ return a > b; })> with a lambda comparator type

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `27e368a87702365d2672404fd819cab3` |

Stdout (all three identical): `closure=1\nfp=42\nset=321\nok\n`

FTM: (no FTM macro for P0315R4)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 27e368a87702365d2672404fd819cab3).