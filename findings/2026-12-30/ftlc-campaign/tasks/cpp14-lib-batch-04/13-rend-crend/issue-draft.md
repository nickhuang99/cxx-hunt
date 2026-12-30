# issue-draft — std::rend / std::crend return __ftl_rev (KNOWN #32, no new issue)

**Repository**: rysana-os/ftlc · **Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic x86_64 · **Flags**: `-std=c++14 -O0` (FTLC_NOCACHE=1)

## DIFF
`std::rend(int[3])` / `std::crend(int[3])` return `__ftl_rev<int>` instead of
`std::reverse_iterator<int*>` / `std::reverse_iterator<const int*>`. `case.cpp` fields `ta=0 tre=0` on ftlc vs `1`
gcc/clang. Min repros: `min_rend_array_type.cpp`, `min_crend_array_type.cpp` (gcc=clang cc=0, ftlc cc=1).
Source: type_traits.hpp:2081 (`rend`), 2087 (`crend`).

## Dedup / status
**#32** (closed; fixed in 0.5.6 per 2026-12-30 comment; present in 0.5.5). **No new issue.**
0.5.6 stage1 binary: both repros cc=0.
