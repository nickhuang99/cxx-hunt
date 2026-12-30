# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++23 (DR20) P2609R3: std::indirectly_unary_invocable is false for a projected range of a move-only rvalue (still uses iter_value_t<I>& instead of indirect-value-t<I>)`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++23 -O0 repro_min.cpp -o out`
**Standard**: ISO C++23 [indirectcallable.traits] `template<indirectly_readable T> using iter_common_reference_t = common_reference_t<iter_reference_t<T>, indirect-value-t<T>>;` and [iterator.indirectcallable] (`indirectly_unary_invocable` / `indirect_unary_predicate` in terms of `indirect-value-t<I>`), as changed by P2609R3 (DR against C++20). `__cpp_lib_ranges` 202302L.
**Reference**: cppreference local mirror `en/cpp/iterator/indirectly_unary_invocable.html` shipped example — the comment there reads `// error (evaluated to false) until P2609R3: this was because 'std::iter_value_t<Proj> &' is the same as 'IntWrapper&' which is not convertible to 'IntWrapper'`; and `en/cpp/iterator/iter_t.html` DR table: `P2609R3 C++20 std::iter_common_reference_t was defined in terms of std::iter_value_t<T>& which incorrectly handled std::projected types that project into rvalue reference types ... defined in terms of /*indirect-value-t*/<T>`.
**Dedup**: GitHub search `repo:rysana-os/ftlc P2609R3` → 0; `iter_common_reference` → 0; `indirectly_unary_invocable` → #1097 (ranges::for_each/clamp/swap_ranges constraints, unrelated); `P2609` → #701 (FTM only); `projected` → #573/#1130/#1097 (unrelated). Not a duplicate.

## repro_min.cpp (minimal, from the cppreference example)
```cpp
#include <concepts>
#include <vector>
struct IntWrapper { int i; explicit IntWrapper(int v): i(v) {} IntWrapper(const IntWrapper&) = delete; IntWrapper(IntWrapper&&) = default; };
int main(){
  std::vector<int> v{1,2,3};
  auto wrap = [](int i){ return IntWrapper{i}; };
  using Proj = std::projected<std::vector<int>::iterator, decltype(wrap)>;
  auto print = [](IntWrapper w){ (void)w.i; };
  static_assert(std::indirectly_unary_invocable<decltype(print), Proj>);
}
```
**Expected** (gcc 16.2.0 / clang 23.1.7): cc=0 (static_assert passes).
**Got** (ftlc 0.5.5): cc=1, `error: static assertion failed` at the static_assert line.

Probe of the sub-terms under ftlc: `indirectly_readable<Proj>=1`, `copy_constructible<print>=1`, `invocable<print&, std::iter_value_t<Proj>&>=0`, `invocable<print&, std::iter_reference_t<Proj>>=1`, `common_reference_with<invoke_result_t<print&, iter_value_t<Proj>&>, ...>=0`, `indirectly_unary_invocable<print,Proj>=0`; gcc+clang all 1.

**Cause** (source 04df8fc):
- `src/rt/prelude/ranges.hpp:121-123` `indirectly_unary_invocable = ... invocable<F&, iter_value_t<I>&> && invocable<F&, iter_reference_t<I>> && common_reference_with<invoke_result_t<F&, iter_value_t<I>&>, ...>` — uses `iter_value_t<I>&` instead of `indirect-value-t<I>` for a projected type (for `projected`, `indirect-value-t<Proj> = invoke_result_t<Fn&, iter_reference_t<I>> = IntWrapper`, whereas `iter_value_t<Proj>& = IntWrapper&` is not invocable for a by-value `IntWrapper` parameter when the copy ctor is deleted).
- `src/rt/prelude/ranges.hpp:125-126` `indirect_unary_predicate` same (`iter_value_t<I>&`).
- `src/rt/prelude/type_traits.hpp:890` `iter_common_reference_t<I> = common_reference_t<iter_reference_t<I>, iter_value_t<I>&>` — same stale wording.
**Note**: FTM `__cpp_lib_ranges` is 201911L in ftlc vs 202302L in gcc/clang — that gap is known #701; this report is the P2609R3 semantics that the macro value tracks.
