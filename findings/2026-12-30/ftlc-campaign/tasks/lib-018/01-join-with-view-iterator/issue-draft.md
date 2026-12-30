# Issue draft — `join_with_view::iterator` / `::sentinel` have no converting constructor from the `!Const` variant (C++23, P2441R2)

**状态**：草稿（HP 复核后才提）。**查重**：`join_with_view` 仅命中 #803 (adaptor 提前物化 vector，无关)；`join_with_view+sentinel` / `join_with_view+const+iterator` / `const_sentinel_t` 均 0 → 新草稿。
**版本**：ftlc 0.5.5 (x64-linux)，HEAD 04df8fc49ed8；gcc 16.2.0 / clang 23.1.7。-std=c++23 -O0，FTLC_NOCACHE=1。
**合并**：本批 01-join-with-view-iterator 与 02-join-with-view-sentinel-sentinel 同根因（`__join_with_it` 没有 `iterator<!Const> -> iterator<Const>` 与 `sentinel<!Const> -> sentinel<Const>` 的转换构造），一条 issue 覆盖。

## Minimal repro — iterator (`min/repro_join_with_const_iterator.cpp` = `min/repro_min.cpp`)
```cpp
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main() {
  std::vector<std::string> v{"ab", "cd"};
  auto jw = v | std::views::join_with('-');
  std::ranges::const_iterator_t<decltype(jw)> cit = jw.begin();
  std::ranges::const_sentinel_t<decltype(jw)> cs = jw.end();
  std::printf("deref=%c eq=%d\n", *cit, (int)(cit == cs));
}
```
## Minimal repro — sentinel (`../02-join-with-view-sentinel-sentinel/min/repro_join_with_const_sentinel.cpp`)
```cpp
#include <ranges>
#include <forward_list>
#include <string>
int main() {
  std::forward_list<std::string> fl{"ab", "cd"};
  auto jw = fl | std::views::join_with('-');
  std::ranges::const_sentinel_t<decltype(jw)> cs = jw.end();
  return (int)(jw.begin() == cs);
}
```

## Actual vs expected
| compiler | compile rc | stdout |
|---|---|---|
| gcc 16.2.0 | 0 | `deref=a eq=0` |
| clang 23.1.7 (gcc16 libstdc++ headers) | 0 | `deref=a eq=0` |
| **ftlc 0.5.5** | **1** | — |

ftlc error (iterator):
```
error: cannot convert '__join_with_it<std::string*, __ranges_single_view<char>>' to '__join_with_it<std::string*, const __ranges_single_view<char>>' in initialization
```
ftlc error (sentinel):
```
error: cannot convert '__join_with_it<std::forward_list<std::string>::iterator, __ranges_single_view<char>>' to '__join_with_it<std::forward_list<std::string>::iterator, const __ranges_single_view<char>>'
```

## Standard reference
- cppreference local mirror `en/cpp/ranges/join_with_view/iterator/iterator.html` ctor (2):
  `constexpr /*iterator*/(/*iterator*/<!Const> i) requires Const && std::convertible_to<ranges::iterator_t<V>, /*OuterIter*/> && std::convertible_to<ranges::iterator_t</*InnerRng*/>, /*InnerIter*/> && std::convertible_to<ranges::iterator_t<Pattern>, /*PatternIter*/>;`
  (C++23 [range.join.with.iterator]/2)
- cppreference local mirror `en/cpp/ranges/join_with_view/sentinel/sentinel.html` ctor (2):
  `constexpr /*sentinel*/(/*sentinel*/<!Const> i) requires Const && std::convertible_to<ranges::sentinel_t<V>, ranges::sentinel_t<const V>>;` (C++23 [range.join.with.sentinel]/2)
- cppreference `en/cpp/ranges/join_with_view.html`: `join_with_view` is a view and `const`-iterable when `const V` satisfies the begin()/end() constraints (the case here: `std::vector<std::string>`).
- ftlc: `src/rt/prelude/ranges.hpp:1920-1981` (`__join_with_it<O,P>`) has no converting constructor between `P` and `const P`; there is no separate sentinel class (`__join_with_view::__e` returns `__join_with_it` when the outer is common).
- Note: `const auto& cjw = jw; cjw.begin()` works on all three (ftlc builds a separate const instantiation) — the failure is specifically the standard converting ctor of the *same* `iterator<Const>`/`sentinel<Const>` type, which generic code like `const_iterator_t<V>` uses.

## Impact
`std::ranges::const_iterator_t<join_with_view<...>>`, `const_sentinel_t<...>`, and `std::ranges::cbegin`-style code over a `join_with` view fail to compile on ftlc while compiling on gcc/clang.
