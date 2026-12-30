# 10-p0515r3-three-way-comparison — 支持

**Feature**: Three-way comparison operator (FTM)* — P0515R3 (with P0768R1, P1185R2) — ISO C++20 [expr.spaceship], [class.compare]
**Why introduced**: the spaceship operator `<=>` returns an ordering class (strong/weak/partial) and a defaulted <=> synthesizes <, >, <=, >=, and ==, letting a single declaration give a class full relational operators.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/default_comparisons.html, operator_comparison.html; FTM __cpp_impl_three_way_comparison 201907L (all three equal)

## 穿透性用例 (case.cpp)
- defaulted operator<=> on a struct (C { int a; int b;}) gives <, ==, !=, >; custom strong_ordering operator<=>; int 1<=>2; std::string spaceship; double partial_ordering with unordered NaN

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `f76257e7602f66738687c4d665e210ad` |

Stdout (all three identical): `c1<c2=1 c1==c2=0 c1!=c2=1 c2>c1=1\nx<y=1 x<=y=1 x>y=0 x!=y=1\nint_lt=1 eq=1\nstr_lt=1\ndbl_lt=1 unord=1\n`

Negative: neg_no_eq.cpp: defaulted <=> on a class whose member lacks <=> is deleted → rejected by all three (1/1/1).

FTM: __cpp_impl_three_way_comparison=201907L (all three equal)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 f76257e7602f66738687c4d665e210ad); negative cases rejected by all three.