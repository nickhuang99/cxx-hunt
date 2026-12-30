# 06-p0702r1-ctad-initializer-list-ctors — 支持

**Feature**: Initializer list constructors in class template argument deduction — P0702R1 — ISO C++20 [over.match.class.deduct]
**Why introduced**: `std::vector v2{v1}` where v1 is a vector must deduce vector<int> (the copy deduction candidate), not vector<vector<int>> — a braced-init-list initializer picks the initializer_list constructor too eagerly for CTAD; the deduction guide set was amended so a single-element list whose element is already the deduced type prefers the copy.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/class_template_argument_deduction.html (P0702R1 example: std::vector v2{v1})

## 穿透性用例 (case.cpp)
- std::vector v1{1,2,3} → vector<int>; v2{v1} → vector<int> (copy, NOT vector<vector<int>>); v3{v1,v2} → vector<vector<int>>; static_asserts on all three deduced types

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `741c3c1da2cf7405992ad80ad49d56fe` |

Stdout (all three identical): `v1=3 v2=3 v3=2 v2.size=3\n`

FTM: __cpp_deduction_guides: ftlc 201703L, clang 201703L, gcc 201907L

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 741c3c1da2cf7405992ad80ad49d56fe).