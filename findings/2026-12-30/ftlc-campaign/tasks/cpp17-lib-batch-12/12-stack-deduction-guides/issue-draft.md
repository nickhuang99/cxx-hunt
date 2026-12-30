# issue-draft — C++23 from_range deduction guides leaked into -std=c++17 (group A: 01,04,09,12)

## status
NEW candidate, no duplicate (dedup-search.txt). Same family as #1371 / #1373 / #1393 (library version gate missing).

## Version
ftlc 0.5.5 (x64-linux), sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7; source snapshot HEAD 04df8fc49ed8; flags `-std=c++17 -O0`

## Repro (one per container; see each slug's repro_min.cpp)
```cpp
// 01: priority_queue
#include <queue>
#include <vector>
int main(){ std::vector<int> v{1,2}; std::priority_queue pq(std::from_range, v); return (int)pq.size(); }
// 04: unordered_multiset  -> std::unordered_multiset s(std::from_range, v);
// 09: unordered_multimap  -> std::unordered_multimap m(std::from_range, v);
// 12: stack               -> std::stack s(std::from_range, v);
```
| compiler | -std=c++17 cc | -std=c++23 cc |
|---|---|---|
| gcc 16.2.0 | 1 (`'from_range' is not a member of 'std'`) | 0 |
| clang 23.1.7 (gcc16 headers) | 1 (`no member named 'from_range' in namespace 'std'`) | 0 |
| **ftlc 0.5.5** | **0** (runs, prints sizes) | 0 |

## Standard basis
- P1206R7 "Ranges-aware construction and insertion" (C++23); cppreference container/{priority_queue,stack,unordered_multiset,unordered_multimap}/deduction_guides: guides from `std::from_range_t` are "(since C++23)". `std::from_range_t`/`std::from_range` themselves are C++23 ([range.utility.hdr]).
- ftlc source: `src/rt/prelude/adaptors.hpp:56,61,273`, `map_set.hpp:1536-1545`, `unordered.hpp:1379-1404` declare the from_range guides/ctors unconditionally; `utility.hpp:271` defines `from_range_t` unconditionally. No `#if __cplusplus >= 202302L`.
