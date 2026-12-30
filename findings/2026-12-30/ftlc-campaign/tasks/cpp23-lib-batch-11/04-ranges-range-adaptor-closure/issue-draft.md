# Issue draft (candidate bug — HP must reproduce before filing)

**Title**: `C++23: std::ranges::range_adaptor_closure<D> is unconstrained (accepts cv-qualified / non-class D)`

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0`
**Command**: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++23 -O0 repro_min.cpp -o out`

## Summary
[range.adaptor.object] (ranges.syn, C++23 / P2387R3) declares the helper base as
`template<class D> requires is_class_v<D> && same_as<D, remove_cv_t<D>> class range_adaptor_closure {};`
ftlc declares it unconstrained: `template <class D> struct __ranges_range_adaptor_closure { using __ftl_ad = void; using __ftl_user_closure = void; };`
(`src/rt/prelude/ranges.hpp:2128`), so `std::ranges::range_adaptor_closure<const Cl>` and `<int>` are well-formed in ftlc
while gcc 16.2.0 / clang 23.1.7 reject them.

## Minimal repro (repro_min.cpp)
```cpp
#include <ranges>
struct Cl : std::ranges::range_adaptor_closure<Cl> { constexpr int operator()(int x) const { return x + 1; } };
int main() { std::ranges::range_adaptor_closure<const Cl> bad{}; (void)bad; return 0; }
```
## Actual vs expected (`-std=c++23 -O0`)
| compiler | compile rc | message |
|---|---|---|
| gcc 16.2.0 | 1 | `template constraint failure for 'template<class _Derived> requires (is_class_v<_Derived>) && (same_as<_Derived, remove_cv_t<_Derived>>) class std::ranges::range_adaptor_closure'` |
| clang 23.1.7 (gcc16 headers) | 1 | `constraints not satisfied for class template 'range_adaptor_closure' [with _Derived = const Cl]` |
| **ftlc 0.5.5** | **0** | (accepted, runs rc=0) |

The positive usage (a derived closure object piped with `|`, composed with `std::views::drop(2)`) is 3-way identical: case.cpp md5 `f185efb49363e6181538392e7e98c44e` → `ok 1 0 0 n=1`.

## Standard reference
- C++23 [range.adaptor.object] + ranges.syn (`template<class D> requires is_class_v<D> && same_as<D, remove_cv_t<D>> class range_adaptor_closure {};`), local ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/ranges.syn.html`;
- cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/range_adaptor_closure.html` (`template<class D> requires std::is_object_v<D> && std::same_as<D, std::remove_cv_t<D>> class range_adaptor_closure { };`).

## Dedup
See dedup-search.txt — no existing issue.
