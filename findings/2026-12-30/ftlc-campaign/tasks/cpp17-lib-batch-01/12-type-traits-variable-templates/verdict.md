# 12-type-traits-variable-templates — 支持

**Feature**: Type traits variable templates (FTM)* — P0006R0
**Why introduced**: Every standard type trait gets a `_v` variable template (std::is_same_v<T,U>, std::is_integral_v<T>, ...) so the trait's value can be used directly without the ::value noise and in constexpr contexts.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_same.html and related — variable templates `_v` for every trait (since C++17).

## 穿透性用例 (case.cpp)
- ~30 _v traits checked by static_assert (is_same_v, is_integral_v, is_floating_point_v, is_const_v, is_pointer_v, is_reference_v, lvalue/rvalue reference, trivially_default_constructible_v, nothrow_move_constructible_v, base_of_v, convertible_v, constructible_v (abstract Base not constructible), destructible_v, polymorphic_v, abstract_v, default/copy constructible_v (unique_ptr not copy-constructible), unsigned/signed/void/null_pointer/arithmetic/trivial/standard_layout);
- used in constexpr variables and in std::conditional_t<std::is_integral_v<long>, int, long>.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `9feaaf10c5e37556f2abc49daa4bfe13` |

Stdout (all three): `vt=1/1/1/1/1/1 sz=4 cond=1 aligned=1`

**Verdict: 支持** — The whole _v family behaves identically on all three (md5 9feaaf10c5e37556f2abc49daa4bfe13).
