# 09-range-for — 支持

**Feature**: Range-for loop (FTM)* — N2930 / N3271 — ISO C++11 [stmt.ranged]
**Why introduced**: shorten `for (It i = begin(c); i != end(c); ++i)` into `for (auto& x : c)`, using member `begin/end` or ADL free `begin/end` and the `auto&& __range = range` semantics.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/range-for.html`. FTM: `__cpp_range_based_for` — ftlc `202211L` vs gcc/clang `200907L` (C++11 value recorded as the older 200907 by gcc/clang; ftlc reports the C++23 value in C++11 mode — a known #701-class FTM discrepancy, not re-filed).

## 穿透性用例
- `case.cpp`: range-for over a C array, `std::vector<int>` with `int&` mutation, `const auto&` read, a user type with member `begin()/end()`, a namespace type with ADL free `begin/end`, a temporary `std::vector<int>{4,5}`, nested range-for with `break`, `continue` skipping even elements.
- `edge_2d_array.cpp`: 2D array with `auto& row` then inner `int x`; `std::initializer_list` temporary `{7,8,9}`; `const int ca[2]` array (gives `cs 30`).
- `neg_no_begin_end.cpp`: range-for over a struct without begin/end — all three reject.

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `493940ea8d1a06bb99739274f412326d` |
| edge_2d_array.cpp | 0/0 | 0/0 | 0/0 | true, md5 `7bd0166518a133491c78191f29c97c39` |
| neg_no_begin_end.cpp | 1 | 1 | 1 | all reject |

Stdout (all three, case.cpp): `sum 10 v 11 21 31 cs 63 rs 26 r2 6 tmp 9 nest 30 odd 4`.

**Verdict: 支持** — member/ADL/temporary/nested range-for agree byte-for-byte; the no-begin/end type is rejected by all three.
