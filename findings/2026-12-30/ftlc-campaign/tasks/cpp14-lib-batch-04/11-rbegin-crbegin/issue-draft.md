# issue-draft — std::rbegin / std::crbegin return __ftl_rev instead of std::reverse_iterator (KNOWN #32, no new issue)

**Repository**: rysana-os/ftlc · **Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic x86_64 · **Flags**: `-std=c++14 -O0` (FTLC_NOCACHE=1)

## DIFF
`case.cpp` fields `ta=0 tb=0 tvi=0` on ftlc vs `1` on gcc/clang (behavior values equal, md5 differs because of those fields).
- `std::rbegin(int[3])` -> `__ftl_rev<int>`, std says `std::reverse_iterator<int*>` (type_traits.hpp:2080)
- `std::crbegin(int[3])` -> `__ftl_rev<int>`, std says `std::reverse_iterator<const int*>`
  (`crbegin` forwards to `rbegin` on `const C&`: type_traits.hpp:2086)
- `std::vector<int>::reverse_iterator` -> `__ftl_rev<int>` (type_traits.hpp:1559)

Minimal repros: `min_rbegin_array_type.cpp`, `min_crbegin_array_type.cpp`, `min_vec_reverse_iterator_type.cpp`,
plus the #32 original `min_find_if_mix.cpp` — all gcc=clang cc=0, ftlc 0.5.5 cc=1 (static_assert failed / no matching
find_if). gcc/clang expected: cc=0, no output.

## Dedup / status
**#32** (closed; 2026-12-30 jrysana update: fixed in 0.5.6; still present in 0.5.5). docs/differences.md:87.
**No new issue.** 0.5.6 stage1 binary compiles all four repros cc=0.
