# issue draft · C++14: brace-initialization of a class with a base class or private member accepted without error (not an aggregate)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++14 -O0` (also accepted in c++17/20/23)

**Minimal reproducer 1** (`min_aggregate_base_class.cpp`):
```cpp
struct B { int b; };
struct D : B { int d = 1; };
int main() { D d{{2}, 3}; return d.b + d.d; }
```
ftlc: cc=0, no diagnostic, `/tmp/x` exits 5.

**Minimal reproducer 2** (`min_aggregate_private.cpp`):
```cpp
class P { int a = 1; public: int b = 2; };
int main() { P p{1, 2}; return p.b; }
```
ftlc: cc=0, no diagnostic, `/tmp/x` exits 2.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++14 -O0)**: both reject, cc=1.
- gcc: `error: no matching function for call to 'D::D(<brace-enclosed initializer list>)'` / `'P::P(...)'`
- clang: `error: no matching constructor for initialization of 'D'` / `'P'`

**Got (ftlc 0.5.5)**: accepted in every -std (c++14/17/20/23). ftlc's own `std::is_aggregate<D>` is 1 even at `-std=c++14`, though C++14 forbids base classes.

**Standard / cppreference citation**:
- ISO C++14 [dcl.init.aggr]/1: an aggregate is an array or a class with no user-provided constructors, no private or protected non-static data members, **no base classes**, no virtual functions.
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/aggregate_initialization.html`: "no base classes (until C++17)", "no private or protected direct non-static data members"; and the NSDMI clause "no default member initializers (since C++11) (until C++14)" (i.e. NSDMI allowed from C++14 — the feature under test).

**Positive check**: `case.cpp` (NSDMI aggregates `S{2,3}`, `S{2}`, `S{}`, nested, array member, constexpr) agrees with all three (md5 d3ee1549ce92b469502e2b08a89a6119), and `neg_too_many.cpp` is rejected by all three. `__cpp_aggregate_nsdmi=201304L` in all three.

**Dedup search** (GitHub API repo:rysana-os/ftlc + author:nickhuang99, 2026-12-30; see dedup-search.txt):
- `aggregate NSDMI` → #1236 (C++11: aggregate init of a class with NSDMI accepted without error — opposite direction); `non-aggregate` → #1289 (C++20 designated initializers on a non-aggregate), #1236, #1234 (is_aggregate trait), #384, #701; `aggregate base class` → #1236, #1234, #1120, #344, #384, #9; `private member aggregate init` → #1289, #1236, #1234; `author:nickhuang99 aggregate` → #1236, #1289, #1234, #1217.
- Closest: **#1289** (designated initializers accepted for a non-aggregate class, C++20) and **#1236** (C++11 NSDMI aggregate). Neither covers C++14 base-class / private-member brace-initialization; not duplicates.
