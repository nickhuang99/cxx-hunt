# Issue draft — std::uses_allocator<std::flat_map/flat_set<...>, Allocator> has no specialization in ftlc

**状态**: 草稿（HP 复核后才提）。**查重**: dedup-search.txt — snapshot 1274 issues, no duplicate.
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8. gcc 16.2.0 / clang 23.1.7 (gcc16 headers) agree on the standard answer.
**类别**: std library / `<flat_map>` `<flat_set>` — missing `uses_allocator` specialization (P0429R9 / P1222R4, C++23).

## Minimal repro (min/min.cpp)
```cpp
#include <flat_map>
#include <flat_set>
#include <memory>
#include <cstdio>
int main() {
    using A = std::allocator<int>;
    std::printf("flat_multimap=%d flat_map=%d flat_set=%d flat_multiset=%d\n",
                (int)std::uses_allocator<std::flat_multimap<int, int>, A>::value,
                (int)std::uses_allocator<std::flat_map<int, int>, A>::value,
                (int)std::uses_allocator<std::flat_set<int>, A>::value,
                (int)std::uses_allocator<std::flat_multiset<int>, A>::value);
}
```

## Expected (gcc 16.2.0, clang 23.1.7 with gcc16 headers)
cc=0, run_rc=0, stdout `flat_multimap=1 flat_map=1 flat_set=1 flat_multiset=1`
(md5 3cba962f4f7076dea8cdd5a3dbb6a54a).
The default adaptor containers are `std::vector<int>` (allocator-aware), and the specialization is
`bool_constant<uses_allocator_v<KeyContainer, Allocator> && uses_allocator_v<MappedContainer, Allocator>>`.

## Got (ftlc 0.5.5)
cc=0, **run_rc=1**, stdout `flat_multimap=0 flat_map=0 flat_set=0 flat_multiset=0`
(md5 9dfafc23b586416971b299875a311b19).

## Root cause (read from ftlc source)
- `/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/alloc_containers.hpp:16`:
  `template <class T, class A> struct uses_allocator : bool_constant<__ftl_uses_alloc<T, A>> {};`
  and `utility.hpp:295`: `__ftl_uses_alloc<T,A>` requires `typename T::allocator_type` convertible from `A`.
  `flat_map/flat_set/flat_multimap/flat_multiset` (mdspan_flat.hpp) have **no `allocator_type`** member,
  so the primary template yields `false`.
- `alloc_containers.hpp` only specializes `uses_allocator` for `tuple`, `stack`, `queue`, `priority_queue`,
  `promise` — there is **no partial specialization for the flat containers** (grep `uses_allocator<` over
  `src/rt/prelude/*.hpp` shows none for flat_*).

## Standard
- [flat.map.defn] / [flat.set.defn] (C++23; local draft `/mnt/sda3/diabloforum/cxx-2026-12-02/flat.multimap.html`,
  `flat.map.syn.html`):
  `template <class Key, class T, class Compare, class KeyContainer, class MappedContainer, class Allocator>
   struct uses_allocator<flat_multimap<Key,T,Compare,KeyContainer,MappedContainer>, Allocator>
     : bool_constant<uses_allocator_v<KeyContainer, Allocator> && uses_allocator_v<MappedContainer, Allocator>> {};`
- cppreference: `cpp/container/flat_multimap/uses_allocator.html` (mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/flat_multimap/uses_allocator.html`), P0429R9.
- Pairs with #701 (FTM macros missing) but is a distinct defect: a type trait is functionally wrong (returns false), not just a macro value.

## Minimal fix suggestion
Add in `mdspan_flat.hpp` (or `alloc_containers.hpp`) partial specializations for the four flat templates
mirroring the standard wording (needs forward declarations of `flat_map<5 params>` etc. — ftlc's internal
templates currently default only `<K,V,C>` with the containers hard-wired, so the specialization must be written
against the actual template-parameter list).
