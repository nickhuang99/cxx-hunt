# issue-draft — C++23 heterogeneous extract(K&&) overload leaked into -std=c++17 (group B: 02,05,07,10,13,20)

## status
NEW candidate, no duplicate (dedup-search.txt). Same version-gate family as #1371/#1373/#1393.

## Version
ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8; flags `-std=c++17 -O0`

## Repro (per container; see each slug's repro_min.cpp)
```cpp
// map (13,20): transparent comparator
#include <map>
#include <string>
#include <string_view>
struct C { using is_transparent = void; bool operator()(std::string_view a, std::string_view b) const { return a < b; } };
int main(){ std::map<std::string,int,C> m{{"a",1}}; auto nh = m.extract(std::string_view("a")); return (int)nh.empty(); }
// unordered_multiset (02,05): transparent hash+eq; unordered_multimap (07,10): same shape
```
| compiler | -std=c++17 cc | -std=c++23 cc |
|---|---|---|
| gcc 16.2.0 | 1 (`no matching function for call to extract(string_view)`) | 0 |
| clang 23.1.7 (gcc16 headers) | 1 (`no matching member function for call to 'extract'`) | n/a (libstdc++16 header macro `__glibcxx_associative_heterogeneous_erasure` not active under clang's header mode -> link error) |
| **ftlc 0.5.5** | **0** (runs) | 0 |

## Standard basis
- P2077R3 "Heterogeneous erasure overloads for associative containers" (C++23): cppreference container/{map,set,unordered_multiset,unordered_multimap}/extract overload (3) `template<class K> node_type extract(K&& x)` "(since C++23)" requires Hash::is_transparent / KeyEqual::is_transparent / Compare::is_transparent.
- ftlc source: `map_set.hpp:1055-1060` `template <class Q> requires(__het_probe<Q>) node_type extract(Q&& k)` and `unordered.hpp:1250-1256` `template <class X> node_type extract(X&& x)` are unconditionally present (no `__cplusplus` gate).
