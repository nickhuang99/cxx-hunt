# issue-draft: std::range_formatter accepts T that violates its class-template constraints (non-formattable / cv-qualified T)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Standard**: C++23 [format.range.formatter] / P2286R8 + LWG 3858 (range_formatter requires `same_as<remove_cvref_t<T>, T> && formattable<T, charT>`)
```
template<class T, class charT = char>
  requires same_as<remove_cvref_t<T>, T> && formattable<T, charT>
class range_formatter;
```
cppreference `cpp/utility/format/range_formatter` (Synopsis shows both `requires` clauses).

## Repro (`repro_min.cpp`)
```cpp
#include <format>
#include <cstdio>
struct NotFmt { int x = 1; };
int main(){
  std::printf("begin\n");
  std::range_formatter<NotFmt> rf;      // ill-formed: NotFmt is not formattable
  std::range_formatter<const int> rf2;  // ill-formed: remove_cvref_t<T> != T
  (void)rf; (void)rf2;
  std::printf("accepted\n");
}
```
## Expected vs actual
- gcc 16.2.0: cc=1 (`template constraint failure for '... std::range_formatter'`)
- clang 23.1.7 (libstdc++ 16.2.0 headers): cc=1 (`constraints not satisfied for class template 'range_formatter'`)
- ftlc 0.5.5: cc=0, run=0, prints `begin` / `accepted`

Each invalid type tested separately to skip the known #410 static_assert-swallow path:
- `std::range_formatter<NotFmt>` -> ftlc cc=0 (gcc=clang cc=1: `formattable<T,char>` unsatisfied)
- `std::range_formatter<const int>` -> ftlc cc=0 (gcc=clang cc=1: `same_as<remove_cvref_t<T>,T>` unsatisfied)

## Evidence in ftlc source (`/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/format.hpp:570-571`)
```
template <class T, class C = char> requires is_same_v<remove_cvref_t<T>, T>
class range_formatter {
```
Only the `same_as<remove_cvref_t<T>, T>` half is present — the `formattable<T, C>` constraint is missing.
(The `const int` case is not rejected either: the requires clause on a class template declaration is evidently not enforced —
note ftlc DOES reject class-template constraint failures in simple own-template probes, so the `range_formatter<const int>`
acceptance is itself worth a look.)

## Dedup (GitHub search API, 2026-12-30)
- `repo:rysana-os/ftlc range_formatter` -> #735 (nested specs for map/pair), #770 (n option vs set_brackets), #1250 (ill-formed `{:?}`/`{:m}` range specs accepted) — all different defects
- `repo:rysana-os/ftlc range_formatter constraint` -> total_count 0
- `repo:rysana-os/ftlc range_formatter formattable` -> total_count 0
