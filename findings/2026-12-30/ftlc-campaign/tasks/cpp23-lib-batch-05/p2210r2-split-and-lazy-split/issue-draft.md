# issue-draft — P2210R2: ftlc accepts std::ranges::split_view<string_view, char> (char is not a forward_range)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++23 -O0` (FTLC_NOCACHE=1)
**Related**: P2210R2 (DR20: views::lazy_split and redesigned views::split)

## Summary
`std::ranges::split_view`'s class template is constrained with `requires forward_range<V> && forward_range<Pattern> && ...` ([range.split.view]). `char` is not a range, so `split_view<string_view, char>` is ill-formed. gcc 16.2.0 and clang 23.1.7 reject; ftlc 0.5.5 accepts the instantiation.

## Minimal repro (`neg_split_char_pattern.cpp`)
```cpp
#include <ranges>
#include <string_view>
using V = std::ranges::split_view<std::string_view, char>;
int main(){ return sizeof(V) > 0 ? 0 : 1; }
```

## Actual vs expected
| compiler | compile rc | message |
|---|---|---|
| gcc 16.2.0 | 1 | `template constraint failure for 'template<class _Vp, class _Pattern> requires (forward_range<_Vp>) && (forward_range<_Pattern>) ...'` (with `_Pattern = char`) |
| clang 23.1.7 (c++/16.2.0 hdr) | 1 | `constraints not satisfied for class template 'split_view' [with _Vp = std::string_view, _Pattern = char]` |
| **ftlc 0.5.5** | **0** | (accepted; binary prints nothing and returns 0) |

Note: `std::views::split(sv, ',')` is valid in all three (the CPO wraps `char` into `single_view<char>`); the bug is the class template itself missing its constraint check. `std::views::lazy_split(sv, ',')` likewise accepted by all three.

## Standard reference
- cppreference (local mirror) `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/split_view.html` (since C++20, redesigned P2210R2): `template< forward_range V, forward_range Pattern > requires ... class split_view;`
- `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/lazy_split_view.html`: `template< input_range V, forward_range Pattern >`.
- `forward_range<char>` is false (char is not a range).

## Dedup
`dedup-search.txt` (anonymous search API, 2026-12-30):
- `repo:rysana-os/ftlc split_view pattern` — 0
- `repo:rysana-os/ftlc split_view constraint` — 0
- `repo:rysana-os/ftlc split_view lazy_split` — 0
Not found → new issue candidate (HP to verify before filing).
