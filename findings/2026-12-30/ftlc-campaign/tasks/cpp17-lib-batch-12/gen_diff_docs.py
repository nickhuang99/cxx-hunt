#!/usr/bin/env python3
import os
GROUP = {'01':'A','02':'B','03':'C','04':'A','05':'B','06':'C','07':'B','08':'C','09':'A','10':'B',
         '11':'C','12':'A','13':'B','14':'C','17':'D','18':'E','20':'B'}
DESC = {
 'A':'C++23 from_range deduction guide leaks into -std=c++17',
 'B':'C++23 heterogeneous extract(K&&) overload (P2077R3) leaks into -std=c++17',
 'C':'merge(source) is unconstrained: accepts a source container with a different key_type',
 'D':'map 4-argument deduction guide map(InputIt, InputIt, Comp, Alloc) missing (deduces pair* as Key)',
 'E':'insert_or_assign accepts a map whose mapped_type is const (assigns to a const member)',
}
FAMILY = {
 'A':'版本门族 #1371 (string_view C++20/23 ctor) / #1373 (ranges) / #1365 (is_clock) / #1233 (pair from tuple) / #1393 (pointer_cast rvalue)；P1206R7 from_range 指南本身在 c++23 是支持的（见 cpp23-lib-batch-06 01-from-range）',
 'B':'版本门族 #1371/#1373/#1365/#1233/#1393；P2077R3 在 c++23 已测支持（cpp23-lib-batch-01 p2077r3-hetero-erase）',
 'C':'无同族已知 issue；#1369 是 set/multiset/multimap 缺 4 参推导指南（不同缺陷）；#1344 是 C++26 异构 try_emplace/insert_or_assign（不同缺陷）',
 'D':'同缺陷已报 #1369（set/multiset/multimap）——本批 map 是同族遗漏，不是新缺陷（HP 可在 #1369 下补一条 map 复现）',
 'E':'无同族已知 issue；#1192 是 insert(std::move(k)) 对不可移动 key 的接受（不同缺陷）',
}
EVID = {
 'A':'ftlc 0.5.5 在 -std=c++17 下 cc=0 且 run 正常；gcc 16.2.0 / clang 23.1.7(-isystem .../16.2.0) 均 cc=1（std::from_range 未声明 / no member named from_range）。-std=c++23 下三方均接受（gcc16/clang16hdr: 0）。ftlc 源码 (04df8fc) adaptors.hpp:56,61,273 / map_set.hpp:1536-1545 / unordered.hpp:1379+ 无条件声明 from_range 指南与 ctor。',
 'B':'ftlc 0.5.5 在 -std=c++17 下 cc=0 且 run=0（extract 返回非空句柄）；gcc16.2.0 / clang23.1.7(gcc16头) 均 cc=1（no matching function for call to extract(string_view)）；-std=c++23 下 gcc16 接受（clang23+gcc16头 缺 libstdc++16 的 heterogeneous erasure 宏，链接时未定义，属该头缺宏）。ftlc 源码 map_set.hpp:1055（requires __het_probe<Q>）/ unordered.hpp:1250（template<class X> extract(X&&) 无约束）无条件提供，无 __cplusplus 门。',
 'C':'ftlc 0.5.5 -std=c++17 下 cc=0：map<int,int>.merge(map<long,int>&) 与 unordered_multiset<int>.merge(unordered_multiset<long>&) 都被接受并真实移动源节点（map 例 ftlc 输出 1=10 3=0 4=0：long 键截断为 int，值未初始化；b 变空），gcc/clang 均 cc=1（no matching function for call to merge）。源码 map_set.hpp:1142 template<class O> void merge(O& o) 无约束（O 任意）；unordered.hpp 继承该 __ftl_assoc。',
 'D':'ftlc 0.5.5 推断 std::map<pair<int,string>*, pair<int,string>* const, greater<int>> 并报 static_assert/operator() 错误（cc=1），gcc16.2.0 与 clang23.1.7(gcc16头) cc=0 且 run 输出 2。源码 map_set.hpp:1514-1545 的 __FTL_ASSOC_GUIDES 宏只有 S(It,It,C)/S(It,It,A)/S(It,It)→ 无 S(It,It,C,A)。',
 'E':'ftlc 0.5.5 -std=c++17 下 cc=0 且 run=1（未赋值/静默），gcc16.2.0 与 clang23.1.7 cc=1（assignment of read-only member pair<const int,const int>::second）。源码 map_set.hpp:1430/1438 insert_or_assign 的 nd->kv.second = static_cast<C&&>(b) 在 Node 的 pair<K,V> 上直接赋值，未检查 mapped_type 可赋值；Node::kv 是 pair<K,V>（非 pair<const K,V>），const V 被剥掉。',
}
SLUGS=sorted(d for d in os.listdir('.') if d[:2].isdigit() and d[:2] in GROUP)
DEDUP = {
 'A':'''# dedup search — from_range deduction guides leak (group A: 01,04,09,12)
method: GitHub search API anonymous, 2026-12-30, q=repo:rysana-os/ftlc is:issue <kw>, 7-8s sleep
  "from_range C++17" -> total 0
  "from_range_t" -> total 1: #318 (closed, vector w{from_range, r} rejected in 0.4.25 — different: reject, not leak)
  "from_range leak" -> total 0
  "P1206R7" -> total 3: #1379 (string::insert_range(int,range) aborts), #1366 (elements_of), #1376 (basic_string *_range) — none about from_range leaking into C++17
  "from_range constructor" -> total 1: #701 (FTM macros)
  "stack from_range" -> total 1: #701
  "priority_queue from_range" -> total 0
  "C++23 overload C++17" -> total 12: #1233 (pair from tuple leak), #1371 (string_view ctor leak), #1393 (pointer_cast rvalue leak), #1373 (ranges leak), #1365 (is_clock leak), #1374, #1364, #1123, #958, #1219, #98, #177 — family confirmed, none about from_range guides
conclusion: no duplicate; same family as #1371/#1373/#1393 (version gate missing) -> candidate NEW (one issue can cover 01/04/09/12 probes).
''',
 'B':'''# dedup search — heterogeneous extract(K&&) leak (group B: 02,05,07,10,13,20)
method: GitHub search API anonymous, 2026-12-30, q=repo:rysana-os/ftlc is:issue <kw>, 7-8s sleep
  "heterogeneous extract" -> total 1: #701 (FTM) — no feature issue
  "extract string_view" -> total 1: #701
  "P2077R3" -> total 0
  "heterogeneous erasure" -> total 1: #701
  "unordered_multiset extract" -> total 0
  "extract K&&" -> total 4: #666, #2, #701, #204 — unrelated
  "C++23 extract overload C++17" -> total 0
  "heterogeneous" -> total 5: #1344 (C++26 heterogeneous try_emplace/insert_or_assign, P2363R5 — C++26 additions, different), #1370 (vector CTAD), #998, #849, #701
conclusion: no duplicate. Same version-gate family as #1371/#1373/#1393 (C++23 library overload accepted in C++17) -> candidate NEW.
''',
 'C':'''# dedup search — unconstrained merge(source) (group C: 03,06,08,11,14)
method: GitHub search API anonymous, 2026-12-30, q=repo:rysana-os/ftlc is:issue <kw>, 7-8s sleep
  "merge containers" -> total 0
  "merge key type" -> total 0
  "merge wrong type" -> total 3: #405, #1265, #870 — unrelated
  "merge unconstrained" -> total 0
  "merge accepts" -> total 6: #1217 (block-scope inline var), #405, #1038, #981, #1265, #870 — unrelated
  "merge ill-formed" -> total 1: #1217 — unrelated
  "merge template" -> total 5: #1217, #1265, #870, #981, #420 — unrelated
  "std::map merge" -> total 0
  "merge unordered_multiset" -> total 0
  "merge map long" -> total 0
conclusion: no duplicate -> candidate NEW (merge(O&) template is unconstrained; also swaps node types/keys and can produce uninitialised values).
''',
 'D':'''# dedup search — map 4-argument deduction guide (group D: 17)
method: GitHub search API anonymous, 2026-12-30, q=repo:rysana-os/ftlc is:issue <kw>, 7-8s sleep
  "map deduction guide allocator" -> total 1: #1369 (set/multiset/multimap 4-arg guide missing) — same defect family, map not listed (body checked: mentions std::map only in the standard-quote line, repro covers set/multiset/multimap only) -> SAME-ROOT-AS #1369 (add-map note), no new issue
  "map 4-argument deduction" -> total 1: #1369
  "deduction guide set" -> 0; "InputIt Comp Alloc deduction" -> 0
conclusion: same family as #1369, not a new issue; HP can append a std::map repro to #1369.
''',
 'E':'''# dedup search — insert_or_assign on map<int, const int> (group E: 18)
method: GitHub search API anonymous, 2026-12-30, q=repo:rysana-os/ftlc is:issue <kw>, 7-8s sleep
  "insert_or_assign const" -> total 1: #1192 (std::set/map accept a key that cannot be moved in insert(std::move(k)) — different defect)
  "mapped_type assignable" -> total 0
  "const mapped_type" -> total 0
  "insert_or_assign template" -> total 0
  "insert_or_assign assignable" -> total 0
  "const mapped" -> total 4: #1125, #789, #701, #793 — unrelated
  "const member assignment" -> total 20 (top: #260, #1126, #1274, #1171, #1055, #979, #1272, #1173, #447, #1185) — unrelated
  "insert_or_assign" -> total 2: #1344 (C++26 heterogeneous overloads), #1192
conclusion: no duplicate -> candidate NEW.
''',
}
DRAFT = {
 'A':'''# issue-draft — C++23 from_range deduction guides leaked into -std=c++17 (group A: 01,04,09,12)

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
''',
 'B':'''# issue-draft — C++23 heterogeneous extract(K&&) overload leaked into -std=c++17 (group B: 02,05,07,10,13,20)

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
''',
 'C':'''# issue-draft — merge(source) is unconstrained: accepts a source container with a different key_type (group C: 03,06,08,11,14)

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
''',
 'D':'''# issue-draft — std::map 4-argument deduction guide missing (group D: 17)

## status
SAME ROOT AS #1369 (open, "C++17: 4-argument deduction guide (InputIt, InputIt, Comp, Alloc) missing for set/multiset/multimap CTAD"). #1369 body does not include std::map; do NOT open a new issue — HP can append a std::map repro to #1369.

## Repro (17-map-deduction-guides/repro_min.cpp)
```cpp
#include <map>
#include <vector>
#include <string>
#include <functional>
#include <memory>
int main(){
    using P = std::pair<int, std::string>;
    using CP = std::pair<const int, std::string>;
    std::vector<P> v{{1, "a"}, {2, "b"}};
    std::map m(v.begin(), v.end(), std::greater<int>(), std::allocator<CP>());
    return (int)m.size();
}
```
| compiler | cc | note |
|---|---|---|
| gcc 16.2.0 | 0 | run 输出 2 |
| clang 23.1.7 (gcc16 headers) | 0 | run 输出 2 |
| **ftlc 0.5.5** | 1 | 推断 `std::map<std::pair<int,string>*, ...>`，`no matching member function for call to operator()(std::pair<int,std::string>*, std::pair<int,std::string>* const)` |

## Standard basis
cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/deduction_guides.html guide (1): `template<class InputIt, class Comp = less<...>, class Alloc = allocator<...>> map(InputIt, InputIt, Comp = Comp(), Alloc = Alloc()) -> map<...>`. ftlc source `map_set.hpp:1514-1545` `__FTL_ASSOC_GUIDES` lacks the 4-parameter `M(It, It, C, A)` form (same as #1369's set/multiset/multimap).
''',
 'E':'''# issue-draft — insert_or_assign accepts a map with const mapped_type (group E: 18)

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
''',
}
for d in SLUGS:
    k=d[:2]; g=GROUP[k]
    open(os.path.join(d,'dedup-search.txt'),'w').write(DEDUP[g])
    open(os.path.join(d,'issue-draft.md'),'w').write(DRAFT[g])
    assert os.path.exists(os.path.join(d,'repro_min.cpp')), d
print('diff docs written', len(SLUGS))
