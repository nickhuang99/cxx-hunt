# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++23: ranges::filter_view accepts a move-only predicate (missing copy_constructible / indirect_unary_predicate constraint)`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++23 -O0 neg_move_only_predicate.cpp -o out && ./out`
**Standard**: ISO C++23 [range.filter.view]: `template<input_range V, indirect_unary_predicate<iterator_t<V>> Pred> requires view<V> && is_object_v<Pred> class filter_view`; [iterator.indirectcallable] `indirect_unary_predicate = indirectly_readable<I> && copy_constructible<F> && predicate<F&, indirect-value-t<I>> && predicate<F&, iterator_reference_t<I>>` (P2609R3 wording). P2494R2 relaxed adaptor storage to movable-box but did NOT relax `indirect_unary_predicate`'s `copy_constructible<F>`.
**Dedup**: GitHub search `repo:rysana-os/ftlc "filter predicate"` → 0; `filter_view` → #833 (common_range/bidir model, unrelated); `movable-box` → 0; `P2494R2` → 0; `indirect_unary_predicate` → 0; `copy_constructible` → 0. Not a duplicate.

## neg_move_only_predicate.cpp (minimal repro)
```cpp
#include <ranges>
#include <vector>
#include <memory>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto pred = [p=std::make_unique<int>(2)](int x){ return x > *p; }; // move-only predicate
  std::ranges::filter_view fv{v, std::move(pred)};                  // must be ill-formed
  int s=0; for (int x : fv) s+=x; std::printf("%d\n", s);
}
```
**Expected** (gcc 16.2.0): `error: class template argument deduction failed ... constraints not satisfied` (because `indirect_unary_predicate<lambda, iterator_t<vector>>` evaluated to false: `'...' does not satisfy 'copy_constructible'`)
**Expected** (clang 23.1.7): `error: no viable constructor or deduction guide for deduction of template arguments of 'std::ranges::filter_view'`
**Got** (ftlc 0.5.5): cc=0; runs and prints `7` (exit 0).

Same with `std::views::filter(std::move(pred))`: gcc (`no match for 'operator|'`), clang (`invalid operands to binary expression`) reject; ftlc accepts and runs.

**Cause** (source 04df8fc): `src/rt/prelude/ranges.hpp:3049-3051` — `__ranges_filter_view`'s requires clause is only
`__ftl_view_param<V> && __ranges_input_range<V> && is_object_v<P> && requires(P& p, __ranges_range_reference_t<V> r) { { std::invoke(p, r) } -> convertible_to<bool>; }`
— it does not require `indirect_unary_predicate<P, iterator_t<V>>` (or `copy_constructible<P>`). The prelude's `indirect_unary_predicate` (ranges.hpp:125) does include `copy_constructible<F>`, so the concept exists; it is just not applied here.
**Note**: FTM `__cpp_lib_ranges` is 201911L in ftlc (gcc/clang 202302L) — that macro gap is known #701; this report is the semantic constraint gap, not the macro.
