# issue-draft — merge(source) is unconstrained: accepts a source container with a different key_type (group C: 03,06,08,11,14)

## status
NEW candidate, no duplicate (dedup-search.txt).

## Version
ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8; flags `-std=c++17 -O0`

## Repro
```cpp
// 14-map-merge / 03-unordered-multiset-merge repro_min.cpp
#include <map>
int main(){ std::map<int,int> a{{1,1}}; std::map<long,int> b{{2L,2}}; a.merge(b); return (int)a.size(); }
```
| compiler | cc | run/out |
|---|---|---|
| gcc 16.2.0 | 1 (`no matching function for call to std::map<int,int>::merge(std::map<long,int>&)`) | - |
| clang 23.1.7 (gcc16 headers) | 1 (`no matching member function for call to 'merge'`) | - |
| **ftlc 0.5.5** | **0** | run=0; with `a{{1,10}}, b{{3,300},{4,400}}` output `1=10 3=0 4=0 | a=3 b=0` (keys truncated to int; mapped values uninitialised; source emptied) |

Same for `std::unordered_multiset<int>::merge(unordered_multiset<long>&)` and `std::unordered_multimap<int,string>::merge(unordered_multimap<long,string>&)` (ftlc splice succeeds, b becomes empty, key truncated).

## Standard basis
- [associative.reqmts] / [unord.req] merge: `template<class C2> void merge(map<Key,T,C2,Allocator>& source)` — the source must be a container with the SAME key_type and value_type (cppreference map/merge (1)-(4): only `map<Key,T,C2,Allocator>` / `multimap<Key,T,C2,Allocator>`); an incompatible source is ill-formed.
- ftlc source: `map_set.hpp:1142` `template <class O> void merge(O& o) { ... }` and `:1201` `template <class O> void merge(O&& o) { merge(o); }` — O is unconstrained; for `!__ord` (unordered) it does `t.code(q->kv.first)` on the source node key and re-inserts the node into a different-hash/不同-key tree (line ~1144-1155).

## Impact
Not just an acceptance leak: the merged node keeps the new key/mapped bytes read as int (uninitialised read of value 0 observed at -O0), and `unordered_multimap::merge` from a different hash object re-hashes with the destination (documented) — but the different key_type case is UB/wrong code, not documented.
