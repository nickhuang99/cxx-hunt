# KNOWN #650 — no new issue

**Title of existing issue**: `std::span<int>::const_iterator differs from the C++23 const_iterator alias` (#650, open)
**Match**: identical repro — `static_assert(std::is_same_v<std::span<int>::const_iterator, std::const_iterator<std::span<int>::iterator>>)`
fails in ftlc 0.5.5 exactly as reported on 0.4.28.

**ftlc 0.5.5 localisation**: `src/rt/prelude/format.hpp:1028` `using const_iterator = const T*;`
and `:1030` `using const_reverse_iterator = __ftl_rev<const T>;` — C++23 [span.overview] says
`using const_iterator = std::const_iterator<iterator>;` / `using const_reverse_iterator = std::const_iterator<reverse_iterator>;`.
`std::const_iterator` (basic_const_iterator) DOES exist in ftlc (type_traits.hpp:1303), so only the two span aliases are wrong.

**Repro_min.cpp** (this dir): prints `has_cbegin=1 same_ci=0 same_cri=0` on ftlc vs `has_cbegin=1 same_ci=1 same_cri=1`
on gcc 16.2.0 / clang 23.1.7 (same output md5 0eb9f42493b9e93236dac867b4e8b1af for gcc/clang).

Dedup record: 03-span/dedup-search.txt.
