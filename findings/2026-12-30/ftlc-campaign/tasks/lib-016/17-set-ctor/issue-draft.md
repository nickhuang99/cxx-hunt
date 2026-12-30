# Issue draft (candidate — HP must reproduce before filing; family issue for 17/18/19/20)

**Title**: std::set/multiset/map/multimap: the 4-argument `(std::from_range, R&&, const Compare&, const Allocator&)` constructor is missing (C++23 P1206R7)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0` (see cmd.txt)

## Minimal repro (set; identical family for multiset / map / multimap)
```cpp
// P1206R7 [container.requirements] set/multiset/map/multimap range constructors:
//   set(from_range_t, R&& rg, const Compare& comp = Compare(), const Allocator& alloc = Allocator());   (12)
//   set(from_range_t, R&& rg, const Allocator& alloc);                                                  (13)
// ftlc map_set.hpp:1270/1273 provides only (from_range, R&&, const allocator_type&) and
// (from_range, R&&, const Cmp& = Cmp()) -- the (from_range, R&&, Cmp, Alloc) 4-arg form is missing.
#include <set>
#include <vector>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> src{3, 1, 2};
  std::set<int> c(std::from_range, src, std::less<int>{}, std::allocator<int>{});
  std::printf("%zu\n", c.size());
}
```

## Observed
gcc 16.2.0 / clang 23.1.7: cc=0, output `3\n`; ftlc 0.5.5: cc=1
`error: no matching constructor for call to 'std::set<int>(const std::from_range_t, std::vector<int>, std::less<int>, std::allocator<int>)'`

```
# repro_min.cp — three-way re-run (-std=c++23 -O0)
gcc_cc=0 run_rc=0 md5=6d7fce9fee47 out='3\n'
clang_cc=0 run_rc=0 md5=6d7fce9fee47 out='3\n'
ftlc_cc=1 err="/home/nick/workspace/01a2c6a1-6914-71f2-8f96-807b54244873/findings/2026-12-30/ftlc-campaign/tasks/lib-016/17-set-ctor/repro_min.cpp:12:17: error: no matching constructor for call to 'std::set<int>(con"
```
Same result for `multiset`, `map`, `multimap` (see ../18-map-ctor, ../19-multiset-ctor, ../20-multimap-ctor repro_result.txt).

## Why
P1206R7 / cppreference `cpp/container/set/set.html` constructor (12):
`set(from_range_t, R&& rg, const Compare& comp = Compare(), const Allocator& alloc = Allocator())  (12)`
ftlc `src/rt/prelude/map_set.hpp:1270` and `:1273` (inside the shared `__FTL_MAP_CTORS`-style macro used by
set/multiset/map/multimap) provide only
  `X(from_range_t, R&& r, const allocator_type&)`  and  `X(from_range_t, R&& r, const Cmp& c = Cmp())`
so the 4-argument `(from_range, range, Compare, Allocator)` overload (and the related 3-arg
`(from_range, R&&, const Allocator&)` works, but `(from_range, R&&, Compare, Allocator)` — the example's 4-arg call —
does not exist). By contrast `map_set.hpp:1882-1883` (`__FTL_OALLOC_CTORS(X)`, used by the flat/unordered family) DOES
declare `X(from_range_t, R&& r, const Cmp& c = Cmp(), const Al& a = Al())` — confirming the ordered
set/multiset/map/multimap macro (`map_set.hpp:1270/1273`) simply missed the 4-arg form.
Two-argument and three-argument `(from_range, R&&)` / `(from_range, R&&, Compare)` calls work in ftlc (case.cpp lines 8-9
compiled in the earlier probe). Only the explicit Compare+Allocator combination fails.

## Dedup
dedup-search.txt -> no duplicate found (#318 closed vector braced-from_range; #1413/#1414/#1415 unrelated; #701 FTM).
File ONE issue for the set/multiset/map/multimap family (17/18/19/20). HP re-check before filing.
