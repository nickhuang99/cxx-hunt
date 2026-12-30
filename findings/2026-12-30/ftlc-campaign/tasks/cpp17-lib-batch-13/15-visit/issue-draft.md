# issue-draft — variant::visit member (C++26) and std::visit<R> (C++20) accepted under -std=c++17 (group G2: 15)

## status
NEW candidate, no duplicate (dedup-search.txt). Same version-gate family as #1365/#1371/#1373.

## Version
ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8; flags `-std=c++17 -O0`

## Repro (15-visit/repro_min.cpp, 15-visit/probe_visit_r.cpp)
```cpp
#include <variant>
int main(){ std::variant<int,double> v = 1; return v.visit([](auto x){ return (int)x; }); }        // C++26 P2637R3
int main(){ std::variant<int,double> v = 1; return std::visit<int>([](auto x){ return (int)x; }, v); } // C++20 P0655R1
```
| compiler | -std=c++17 cc | notes |
|---|---|---|
| gcc 16.2.0 | 1 (`'class std::variant<int, double>' has no member named 'visit'` / `no matching function for call to 'visit<int>'`) | |
| clang 23.1.7 (gcc16 headers) | 1 | |
| **ftlc 0.5.5** | **0** (runs) | also 0 at -std=c++23 / -std=c++26 |

## Standard basis
- cppreference `variant/visit2`: member `variant::visit` "(since C++26)" (P2637R3); `template<class R> visit<R>` "(since C++20)" (P0655R1).
- ftlc source: `src/rt/prelude/vocabulary.hpp:542-544` adds `variant::visit` member templates unconditionally; `vocabulary.hpp:352` `template <class R, class F, class... V> visit(F&&, V&&...)` exists unconditionally.
