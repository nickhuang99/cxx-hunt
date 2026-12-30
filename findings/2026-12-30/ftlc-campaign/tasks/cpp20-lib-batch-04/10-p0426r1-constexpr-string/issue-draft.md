# issue-draft — C++20 constexpr `std::string`: out-of-bounds subscript in constant evaluation is accepted

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

`std::string::operator[](5)` on a length-2 constexpr string is undefined behaviour; inside
constant evaluation a core constant expression must not evaluate UB ([expr.const]/5),
so `constexpr int f(){ std::string s="ab"; return (int)s[5]; } static_assert(f()==0);`
is ill-formed. gcc 16.2.0 and clang 23.1.7 reject it (non-constant condition / non-integral
constant expression). ftlc 0.5.5 accepts the program and the `static_assert` passes.

Note: this is a **runtime-bound-check-free** path — `s.at(5)` also compiles in ftlc, whereas
gcc/clang reject both. (Compare 11-p1004r2: constexpr `std::vector<int>{1,2}[3]` IS rejected by
ftlc too — so the gap is in the `std::string` constexpr path, not the evaluator in general.)

## Reproduction (`repro_min.cpp`)

```cpp
#include <string>
constexpr int f() { std::string s = "ab"; return (int)s[5]; }  // UB at constant evaluation
static_assert(f() == 0);
int main() {}
```

## Observed

| Compiler | compile rc | note |
|---|---|---|
| ftlc 0.5.5 | **0** | accepts; static_assert passes |
| gcc 16.2.0 | 1 | `error: non-constant condition for static assertion` (libstdc++ basic_string.h:1393 `__glibcxx_assert_fail` not constexpr) |
| clang 23.1.7 | 1 | `error: static assertion expression is not an integral constant expression` |

Variants all accepted by ftlc (cc=0): `s[10]`, returning `s[5]` from a constexpr function,
`s.at(5)`. gcc rejects each.

## Standard basis

- [expr.const]/5 (a core constant expression may not evaluate an operation whose evaluation
  would exhibit undefined behaviour) ; [string.access] (`operator[]` requires `pos < size()`).
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string.html` ;
  P0426R1/P1032R1/P0980R1 (constexpr std::string).

## Side note (known #701, NOT filed separately)

`__cpp_lib_constexpr_string` is defined to 201907L by gcc/clang, but is NOT defined by ftlc —
this belongs to known issue #701 (feature-test macros), mentioned only for completeness.

## Dedup

Search log: `dedup-search.txt` — `constexpr string out of bounds` (1 unrelated #122),
`constexpr evaluation undefined behavior` (0), `constexpr vector index` (7 unrelated),
`author:nickhuang99 constexpr string` (2 unrelated: #1297 #1263). Two queries hit the
anonymous rate limit (core 60/h exhausted) — honestly noted. New issue.

<!-- ftlc-conformance-055-cpp20lib-b04:10 -->
