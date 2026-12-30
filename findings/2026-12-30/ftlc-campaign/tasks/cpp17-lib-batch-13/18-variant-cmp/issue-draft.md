# issue-draft — C++20 comparison operators accepted under -std=c++17 (group G1: 04, 06, 11, 18)

## status
NEW candidate, no duplicate (dedup-search.txt). Same version-gate family as #1365/#1371/#1373.

## Version
ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8; flags `-std=c++17 -O0`

## Repro (each slug has repro_min.cpp)
```cpp
// 04 / 06: operator== on std::to_chars_result / std::from_chars_result is C++20 (cppreference "since C++20")
#include <charconv>
int main(){ char b[8]; auto r = std::to_chars(b, b+8, 1); return r == r; }
// 11 / 18: operator<=> on std::monostate / std::variant is C++20 ([variant.relops])
#include <variant>
int main(){ std::variant<int,double> a = 1, b = 2; return (a <=> b) > 0; }
```
| compiler | -std=c++17 cc | -std=c++20 cc |
|---|---|---|
| gcc 16.2.0 | 1 (no match for operator== / expected primary-expression before '>' ) | n/a |
| clang 23.1.7 (gcc16 headers) | 1 | n/a |
| **ftlc 0.5.5** | **0** (runs) | 0 |

## Standard basis
- cppreference `utility/to_chars_result` / `utility/from_chars_result`: `operator==(...)` "(since C++20)"; `operator!=` synthesized.
- cppreference `utility/variant/operator_cmp` and `utility/variant/monostate`: `operator<=>` "(since C++20)".
- ftlc source: `src/rt/prelude/algorithm_more.hpp:213,208` define `friend bool operator==` inside `to_chars_result` / `from_chars_result` unconditionally; `src/rt/prelude/vocabulary.hpp:585-592` define `operator<=>` for `variant` / `monostate` without a `__cplusplus` gate.
