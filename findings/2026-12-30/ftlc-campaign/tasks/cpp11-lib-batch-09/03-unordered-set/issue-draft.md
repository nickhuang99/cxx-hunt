# issue-draft — C++17/C++20 container members leak into -std=c++11 (extract / merge / try_emplace / contains)

## status
NEW candidate. Dedup done (dedup-search.txt): no issue for `-std=c++11`. Related open issues under `-std=c++17` exist (#1414 heterogeneous extract, #1415 merge unconstrained, #1413 from_range guides, #1371/#1373 version-gate family) — same root (missing `__cplusplus` gate in the embedded library image), but the new report is the **C++11** flag where the members are even further out of range.

## Version
ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; flags `-std=c++11 -O0`

## Repro (each file in the sibling slug dirs; all in this batch)
```cpp
// 03-unordered-set/min_repro.cpp
#include <unordered_set>
int main() { std::unordered_set<int> s{1}; return s.contains(1) ? 0 : 1; }
// 04-unordered-multiset/min_repro.cpp
#include <unordered_set>
int main() { std::unordered_multiset<int> s{1,2}; auto nh = s.extract(1); return (int)nh.empty(); }
// 05-unordered-map/min_repro.cpp
#include <unordered_map>
int main() { std::unordered_map<int,int> m; auto p = m.try_emplace(1, 2); return (int)p.second; }
```
plus 04-unordered-multiset/probe_merge.cpp (`std::set<int>::merge`, C++17).

| compiler | -std=c++11 cc | run |
|---|---|---|
| gcc 16.2.0 | 1 (`has no member named 'contains' / 'extract' / 'try_emplace' / 'merge'`) | n/a |
| clang 23.1.7 (gcc16 headers) | 1 (`no member named ...`) | n/a |
| **ftlc 0.5.5** | **0** | runs (contains: rc=1 exit code of program, extract/merge: rc=0, try_emplace: rc=1) |

## Standard basis
- `contains()` is C++20 (P0458R2) — cppreference container/unordered_set/contains "(since C++20)".
- `extract()` / `merge()` / `try_emplace()` are C++17 (P0083R3, P0083R3/P0220? try_emplace P0137? — actually try_emplace is P0083R3-era C++17, cppreference unordered_map/try_emplace "(since C++17)").
- Under `-std=c++11` these members must not exist at all.

## Notes
Same newer-standard leak family as #1371, #1373, #1413, #1414, #1415.
