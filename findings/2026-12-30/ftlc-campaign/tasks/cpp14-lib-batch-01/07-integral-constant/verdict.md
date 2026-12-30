# 07-integral-constant — 支持

**Feature**: Improved std::integral_constant (FTM)* — N3545
**Why introduced**: N3545 gives std::integral_constant a constexpr noexcept operator()() so it can serve as a compile-time function object (and every type trait, which derives from it, becomes callable).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/integral_constant.html

## 穿透性用例 (case.cpp)
- static_assert: value/value_type/type, operator()(), true_type/false_type callable, noexcept, conversion operator, explicit operator() call, constexpr use, predicate-style check via Pred{}(), trait object callable (is_integral<int>() etc.); runtime print.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `3cd92147cbe2fc9bc0ef6c6520435612` |

Stdout (all three, case.cpp): `42 42 42 1 1 14`

**Verdict: 支持** — All N3545 static_asserts compile and output is byte-identical on all three (cc=0, run=0, md5 3cd92147). operator()() is present, constexpr and noexcept on ftlc.

FTM: `__cpp_lib_integral_constant_callable` = 201304L on all three (gcc/clang print 201304 without L).
