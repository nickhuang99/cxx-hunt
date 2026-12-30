DIFF 3 of 4 (same root cause) — ranges::crbegin accepts a non-const-only range
See 03-ranges-cbegin/issue-draft.md for the full write-up and minimal repro
(03-ranges-cbegin/repro_min.cpp; the same MutOnly shape with std::ranges::crbegin is in this dir's repro_min.cpp).
Summary: ftlc 0.5.5 cc=0 (gcc 16.2.0 / clang 23.1.7 cc=1) because __ftl_pconst
(ftlc src/rt/prelude/ranges.hpp:4322) falls back to the non-const range when const R is not a range.
Standard: C++20 [range.access.crbegin] — expression-equivalent to ranges::* on static_cast<const T&>(E).
Dedup: 0 matching GitHub issues (dedup-search.txt).
