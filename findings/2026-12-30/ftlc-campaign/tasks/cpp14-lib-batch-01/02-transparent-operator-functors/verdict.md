# 02-transparent-operator-functors — DIFF

**Feature**: Transparent operator function objects (FTM)* — N3421
**Why introduced**: N3421 adds the void specializations std::less<> / greater<> / less_equal<> / greater_equal<> / equal_to<> / not_equal_to<> with deduced parameter types and an `is_transparent` typedef, enabling heterogeneous comparisons (used by N3657 associative lookup).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/less.html; /mnt/sda3/diabloforum/cxx-2026-12-02 (function.objects synopsis)

## 穿透性用例 (case.cpp)
- presence of `is_transparent` on all six void specializations checked with a voider trait, absence on `less<int>`; mixed int/double/float calls; pointer comparison; user type with homogeneous operator<; constexpr call of less<>{}(1,2); less<> != less<int> and less<int> keeps first_argument_type.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `48b1f8d234be301806e0be70b074b83b` |
| probe_ctad_less.cpp | 1/NA | 1/NA | 0/0 | DIFF |

Stdout (all three, case.cpp): `1 0 1 1 1 1 1 1 1 1 1`

**Verdict: DIFF** — case.cpp agrees on all three (cc=0, run=0, md5 48b1f8d2): all six void specializations present and transparent, deduced comparisons and constexpr call match. DIFF probe: `std::less l;` (class template argument deduction, a C++17 feature) is accepted by ftlc under -std=c++14 while gcc=clang reject (they accept it at -std=c++17). This is the generic std-mode leak (docs/differences.md: every -std=c++<26 compiles C++23); dedup 0 hits (CTAD std::less) — draft in issue-draft.md.

FTM: `__cpp_lib_transparent_operators`: ftlc 201510L, clang 201510 (no L suffix), gcc 16.2 does not define it under -std=c++14 unless <version>/__glibcxx_want_all is included → no ftlc-vs-clang value difference; gcc's absence is a header-layout choice (bits/version.h gates it on __glibcxx_want_transparent_operators).

## 探针 (DIFF)
ftlc cc=0 run=0 (l(1,2) -> return 0), gcc cc=1 `missing template arguments before 'l'`, clang cc=1 `use of class template 'std::less' requires template arguments`. gcc=clang accept at -std=c++17/20.

See `issue-draft.md` and `dedup-search.txt` for the duplicate check.
