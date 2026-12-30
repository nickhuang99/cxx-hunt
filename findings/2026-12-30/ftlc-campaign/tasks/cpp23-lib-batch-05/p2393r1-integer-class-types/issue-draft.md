# issue-draft — P2393R1: iota_view<unsigned __int128> uses a 8-byte difference_type; size()/distance() is wrong for >2^64 ranges

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8 (0.5.5 release target)
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++23 -O0` (FTLC_NOCACHE=1)
**Related paper**: P2393R1 (DR20: Cleaning up integer-class types; LWG 3366, LWG 3376)

## Summary
For `std::views::iota((unsigned __int128)0, (unsigned __int128)1 << 100)`, gcc 16.2.0 and clang 23.1.7 (libstdc++ 16.2.0 headers) give the view a wide difference type so `size()` is `2^100`; ftlc 0.5.5 uses an 8-byte `range_difference_t` (`long`) and reports `size() == 0`.

## Minimal repro (`repro_min.cpp`)
```cpp
#include <ranges>
#include <cstdio>
int main(){
  auto v = std::views::iota((unsigned __int128)0, (unsigned __int128)1 << 100);
  printf("size_eq_2pow100=%d diff_sz=%zu\n",
         (int)(v.size() == ((unsigned __int128)1 << 100)),
         sizeof(std::ranges::range_difference_t<decltype(v)>));
}
```

## Actual vs expected
| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 0 | `size_eq_2pow100=1 diff_sz=32` |
| clang 23.1.7 (c++/16.2.0 headers) | 0 | `size_eq_2pow100=1 diff_sz=32` |
| clang 23.1.7 (c++/11 headers) | 0 | `size_eq_2pow100=1 diff_sz=16` |
| **ftlc 0.5.5** | 0 | **`size_eq_2pow100=0 diff_sz=8`** |

Also: `sizeof(std::ranges::range_difference_t<std::ranges::iota_view<__int128,__int128>>)` → gcc/clang 32, ftlc 8.
`v.size() >> 100` → gcc/clang 1, ftlc 0.

## Standard reference
- P2393R1 / [iterator.traits], [iterator.cust.move], [range.iota.view]: `iterator_traits`/`incrementable_traits` of an integer-class-like type (`__int128`) must not collapse to `ptrdiff_t`; `iota_view`'s `difference_type` must be an integer-class type wide enough for the range (`2^100` is not representable in 64-bit).
- cppreference (local mirror) `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/is-integer-like.html` DR table: LWG 3366 (P2393R1) "the conversion between an integer-class type and its corresponding integer type was not guaranteed to produce a representable value — guaranteed"; LWG 3376 "integer-class types could only be class types — also allowed non-class types".

## Dedup
Searched GitHub (anonymous search API, 2026-12-30); see `dedup-search.txt` in this directory:
- `repo:rysana-os/ftlc iota_view __int128` — 0
- `repo:rysana-os/ftlc range_difference_t` — 0
- `repo:rysana-os/ftlc integer-class` — 28 (nearest #998 variant/optional, #1132 ranges::size member ref, #199 __int128 enum underlying; none about iota_view difference type)
- `repo:rysana-os/ftlc __int128 128-bit difference` — 0
- `repo:rysana-os/ftlc iota_view size` — 0
Not found → new issue candidate (HP to verify before filing).
