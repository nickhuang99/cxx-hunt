# issue-draft — insert_or_assign accepts a map with const mapped_type (group E: 18)

## status
NEW candidate, no duplicate (dedup-search.txt).

## Version
ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8; flags `-std=c++17 -O0`

## Repro (18-insert-or-assign/repro_min.cpp)
```cpp
#include <map>
int main(){ std::map<int, const int> m{{1,1}}; m.insert_or_assign(1, 5); return (int)m.size(); }
```
| compiler | cc | run |
|---|---|---|
| gcc 16.2.0 | 1 (`assignment of read-only member 'std::pair<const int, const int>::second'`) | - |
| clang 23.1.7 (gcc16 headers) | 1 (`cannot assign to non-static data member 'second' with const-qualified type 'const int'`) | - |
| **ftlc 0.5.5** | **0** | run=1 |

## Standard basis
[map.modifiers] insert_or_assign assigns `std::forward<M>(obj)` to the mapped_type — requires `is_assignable_v<mapped_type&, M&&>`; `const int` is not assignable, so the call is ill-formed.
ftlc source: `map_set.hpp:1430-1443` (`__ftl_tnode` stores `pair<K,V> kv` at :79, so V is not const; `nd->kv.second = static_cast<C&&>(b)` compiles and silently writes through where std::pair<const K, const V> would be read-only). The same likely applies to try_emplace's assign path? (try_emplace constructs only — not affected).
