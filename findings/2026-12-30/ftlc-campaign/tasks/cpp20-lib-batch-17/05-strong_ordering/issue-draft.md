# C++20: comparison category types (`strong_ordering`/`weak_ordering`/`partial_ordering`) implicitly convert to/from `int` and `bool`

**Status**: NEW issue candidate. Related/existing: #1295 (`partial_ordering -> weak_ordering` implicit conversion accepted — same family, different direction).

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp` in this directory)

```cpp
#include <compare>
int main() {
  std::strong_ordering s = std::strong_ordering::less;
  int i = s;                    // ill-formed per [cmp.categories]
  bool b = s;                   // ill-formed
  std::strong_ordering s2 = 5;  // ill-formed
  return (i == -1 && b && (s2 == 0)) ? 0 : 1;
}
```

| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 1 | `error: cannot convert 'std::strong_ordering' to 'int' in initialization` / `could not convert 's' from 'std::strong_ordering' to 'bool'` |
| clang 23.1.7 | 1 | `error: no viable conversion from 'std::strong_ordering' to 'bool'` |
| **ftlc 0.5.5** | **0** | **exit code 0** (i == -1, b == true, s2 == 0) |

## Consequence (all from the same root cause)

- `std::strong_ordering s = 5;` compiles — int converts to an ordering category.
- `bool b = s;` and `if (s)` compile — ordering converts to bool.
- `std::is_eq(1)` / `std::is_lt(2)` compile because ftlc declares `is_eq(partial_ordering)` and `int -> partial_ordering` converts (while `std::is_invocable_v<decltype(std::is_eq), int>` is 1 in ftlc and 0 in gcc/clang).
- `std::sort(v.begin(), v.end(), std::compare_three_way{})` compiles in ftlc (the ordering result converts to bool), whereas gcc/clang reject (`no viable conversion from 'strong_ordering' to 'bool'` in stl_heap.h/stl_algo.h).
- `std::weak_ordering w = std::partial_ordering::less;` compiles — this one is **#1295** (already reported).
- `std::strong_ordering s = std::partial_ordering::unordered;` compiles (partial->strong, same family as #1295).

## Standard basis

- ISO C++20 [cmp.categories]: the only conversions are `strong_ordering -> weak_ordering`, `strong_ordering -> partial_ordering`, `weak_ordering -> partial_ordering`. There is NO conversion to/from `int` or `bool` (comparisons are only with the literal `0`).
- cppreference local mirror: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/strong_ordering.html`, `weak_ordering.html`, `partial_ordering.html` ("Comparison operators are defined between values of this type and literal 0").
- ISO draft local: `/mnt/sda3/diabloforum/cxx-2026-12-02/cmp.categories.html` (if present), `utility.html`.

## Observed ftlc source (read-only, /tmp/rysana-os-ftlc-04df8fc)

- `src/front/parser_impl.h:5149`: `ordering_type(n == "strong_ordering" ? 0 : n == "weak_ordering" ? 1 : 2)` — the parser maps the three ordering types onto an internal ordering type that behaves like an integer (permissive conversions).
- `src/rt/prelude/utility.hpp:116-121`: `is_eq/is_neq/is_lt/is_lteq/is_gt/is_gteq` take `partial_ordering` by value, so any int/ordering converts in.
- `src/rt/prelude/utility.hpp:57`: `struct compare_three_way`.

## Suggested fix

Make the comparison category types real class types with only the three defined conversions and the literal-0 comparison operators (no conversion operator to bool/int, no converting constructor from int).

## Dedup

See `dedup-search.txt`: #1295 is the only existing categories-conversion issue (partial->weak); int<->ordering and ordering->bool are not covered. Queries `is_eq`, `is_eq int`, `compare_three_way_result`, `sort compare_three_way`, `ordering to bool` → 0 relevant.
