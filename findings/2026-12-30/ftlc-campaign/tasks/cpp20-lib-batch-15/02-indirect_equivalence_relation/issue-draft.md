# issue-draft — indirect_* concepts accept predicates callable on only one of the four indirect-callable combinations

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Related**: #1258 (P2609R3, `indirectly_unary_invocable` — the UNARY concept; different concept, same area), #1097, #1256, #1130 (unrelated constraints). None covers these three concepts.

## Summary

`std::indirect_binary_predicate<F, I1, I2>` (and its siblings `indirect_equivalence_relation`,
`indirect_strict_weak_order`) must require that `F` is callable/valid with **all four** combinations of
`indirect-value-t<I>` (= `iter_value_t<I>&` for a plain iterator) and `iter_reference_t<I>` for the two
iterator types, per [iterator.concept.indirectbinarypredicate] / [iterator.concept.indirectequivalencerelation]
/ [iterator.concept.indirectweakorder] (C++20 wording; P2609R3 changed `iter_value_t<I>&` to
`indirect-value-t<I>`, which for a projected type is the projection result).

In ftlc 0.5.5 the three concepts only check **one** combination:

- `src/rt/prelude/type_traits.hpp:1066`
  `indirect_binary_predicate = indirectly_readable<A> && indirectly_readable<B> && copy_constructible<F> && predicate<F&, iter_reference_t<A>, iter_reference_t<B>>`
- `src/rt/prelude/ranges.hpp:127-129` `indirect_equivalence_relation` — same single `iter_reference_t` combination
- `src/rt/prelude/ranges.hpp:130-132` `indirect_strict_weak_order` — same single combination
  (the definition in `ranges.hpp` duplicates/overrides the `type_traits.hpp` one)

So a predicate accepting only same-category arguments (`(int&, int&)` or `(int, int)` but NOT the mixed
`(int&, int)` / `(int, int&)`) is accepted for an iterator whose `iter_value_t<T>` = `int` and
`iter_reference_t<T>` = `int` (a `*i` returning a prvalue). gcc 16.2.0 / clang 23.1.7 (GCC 16 libstdc++) reject it.

## Minimal repro (`repro_min.cpp`)

```cpp
#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
struct Pure {
  template<class A, class B> requires (std::is_lvalue_reference_v<A> == std::is_lvalue_reference_v<B>)
  bool operator()(A&&, B&&) const { return true; }
};
int main(){
  std::printf("ibp=%d ier=%d isw=%d\n",
    (int)std::indirect_binary_predicate<Pure, ByVal, ByVal>,
    (int)std::indirect_equivalence_relation<Pure, ByVal, ByVal>,
    (int)std::indirect_strict_weak_order<Pure, ByVal, ByVal>);
  return 0;
}
```

**Expected** (gcc 16.2.0 / clang 23.1.7): `ibp=0 ier=0 isw=0` (cc=0, run=0).
**Got** (ftlc 0.5.5): `ibp=1 ier=1 isw=1` (cc=0, run=0).

Sub-term probe (`probe_ftlc_source_terms.cpp`, all three compilers identical):
`predicate<Pure&, int&, int&>=1`, `predicate<Pure&, int, int>=1`, `predicate<Pure&, int&, int>=0`,
`predicate<Pure&, int, int&>=0`; `iter_value_t<ByVal>=int`, `iter_reference_t<ByVal>=int`.
The four combinations required by the standard are
`(iter_value_t&, iter_value_t&)`, `(iter_value_t&, iter_reference_t)`, `(iter_reference_t, iter_value_t&)`,
`(iter_reference_t, iter_reference_t)`; the mixed pair `(int&, int)` is false, so the concept must be false.

## Notes

- ftlc FTM `__cpp_lib_concepts` 202002L vs gcc/clang 202207L and `__cpp_lib_ranges` 201911L vs 202110L —
  known #701 (FTM only; not the cause of this semantic difference).
- `indirectly_comparable` (`type_traits.hpp:1068`) also routes through `indirect_binary_predicate`; the probe
  `indirectly_comparable<ByVal*, ByVal*, Pure>` is 1 in all three (its `predicate<R&, __ftl_proj_ref...>` check
  is already per-combination but the concept chain differs — not part of this report's observed DIFF).
  See `results` in the batch: only the three concepts above diverge.
- Reproduce in `cpp20-lib-batch-15/01-indirect_binary_predicate/` (`case.cpp`, `repro_min.cpp`,
  `probe_ftlc_source_terms.cpp`, `cmd.txt`, `result.txt`, `verdict.md`); 02 and 03 are the same root cause
  with their own `case.cpp`.

**Cause / fix sketch**: define the three concepts with all four `predicate` / `equivalence_relation` /
`strict_weak_order` terms over `indirect-value-t<I>` and `iter_reference_t<I>`, as libstdc++ does in
`bits/iterator_concepts.h` (`indirect_binary_predicate` has 4 `predicate` terms, lines 733-739; likewise
`indirect_equivalence_relation` 742-749 and `indirect_strict_weak_order` 752-758).
