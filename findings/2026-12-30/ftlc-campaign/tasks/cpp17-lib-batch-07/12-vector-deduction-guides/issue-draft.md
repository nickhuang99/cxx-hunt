# issue-draft — std::vector CTAD: a heterogeneous braced initializer list is deduced from the
#   FIRST element only, and the rest is checked by narrowing instead of by common type
#   (gcc/clang: value_type = the common type of the list, e.g. double for {1, 2.0})

## status
NEW — candidate, no duplicate found in GitHub search (see dedup-search.txt). HP to review before filing.

## minimal repro A (repro_min.cpp)
```cpp
#include <vector>
#include <type_traits>
int main() {
    std::vector v{1, 2.0};                     // gcc/clang: std::vector<double>{1.0, 2.0}
    static_assert(std::is_same_v<decltype(v), std::vector<double>>);
    return v.size() == 2 ? 0 : 1;
}
```
ftlc: `error: narrowing conversion of a constant from 'double' to 'int' in a braced initializer`
(gcc rc=0, clang rc=0, both run rc=0)

## minimal repro B (repro_min_b.cpp) — the mirror image
```cpp
#include <vector>
#include <type_traits>
int main() {
    std::vector v{2.0, 1};                     // gcc/clang: ill-formed — narrowing to value_type int
    static_assert(std::is_same_v<decltype(v), std::vector<int>>);
    return 0;
}
```
gcc: `error: narrowing conversion of '2.0e+0' from 'double' to 'int' [-Wnarrowing]`
clang: `error: type 'double' cannot be narrowed to 'value_type' (aka 'int') in initializer list`
ftlc: cc=0, emits an empty binary that exits rc=2 (accepts an ill-formed program).
Type probe: ftlc deduces `std::vector<double>` here, gcc/clang deduce `std::vector<int>`.

## root cause (as measured)
ftlc takes the element type for a braced list from the FIRST element and then rejects
widening-incompatible later elements with a narrowing diagnostic; the standard instead makes the
deduced `value_type` the element type of the `initializer_list<value_type>` constructor
candidate, i.e. the list is homogeneous after implicit conversion rules (list-initialization
common type), so `{1, 2.0}` gives `double` and `{2.0, 1}` gives `int` (then narrowing fails).
Consequence: ftlc rejects valid code (A) and accepts ill-formed code (B) — a bidirectional DIFF.

## standard / cppreference basis
- P0433R2 (C++17) / [over.match.class.deduct] + [dcl.init.list]: the implicitly generated guide
  from `vector(initializer_list<value_type>, const Allocator& = Allocator())` deduces `value_type`
  from the whole braced list.
- cppreference local pages:
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector/deduction_guides.html`
  (guide (1) iterator range; the initializer_list candidate comes from the class's own constructors)
  and `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/class_template_argument_deduction.html`
  (implicit deduction guides from constructors).

## three-way result (-std=c++17 -O0)
| file | gcc | clang | ftlc |
|---|---|---|---|
| case.cpp (positive, homogeneous) | 0 / runs | 0 / runs | 0 / runs — identical md5 5e81db1321c483a739197858b3a36e7f |
| probe_a.cpp `std::vector v{1, 2.0}` | cc=0 | cc=0 | cc=1 (narrowing) |
| probe_b.cpp `std::vector v{2.0, 1}` | cc=1 (narrowing) | cc=1 (narrowing) | cc=0, run rc=2, empty stdout |
| repro_min.cpp | cc=0, run=0 | cc=0, run=0 | cc=1 |
| repro_min_b.cpp | cc=1 | cc=1 | cc=0, run=2 |

Probe: `template<class> struct X; X<decltype(v)> x;` — gcc/clang print
`X<std::vector<double, std::allocator<double>>>` for A and `X<std::vector<int,...>>` for B,
ftlc prints `X<std::vector<double>>` for B (value_type = double, so the narrowing check never
fires and `{2.0, 1}` initializes a vector<double>).

## version
ftlc 0.5.5 (x64-linux), source snapshot `04df8fc49ed8`; flags `-std=c++17 -O0`, `FTLC_NOCACHE=1`.
