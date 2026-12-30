# 09-omitting-memory-allocations — DIFF

**Feature**: Omitting/extending memory allocations — N3664 — ISO C++14 (Clarifying Memory Allocation; wording-only, no syntax)
**Why introduced**: give implementations the freedom to omit/merge replaceable allocation calls (e.g. elide `new`/`delete` pairs), aligning C++ with the as-if rule; no feature-test macro exists.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/new.html`, `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/delete.html`; ISO draft [expr.new]/[expr.delete]/[basic.stc.dynamic.allocation].

## 穿透性用例 (case.cpp)
`new`/`delete` on a class with class-specific `operator new`/`operator delete` and counters, `new T[3]`/`delete[]`, placement `new (buf) Plain{7}`, `std::allocator<Plain>::allocate/deallocate`.
Companion: `alloc_construct.cpp` (= `min_allocator_construct.cpp`) uses the C++14 `std::allocator::construct`/`destroy` API.

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `9bb2ef7469395cdc6d3cf5ce885fb00e` |
| alloc_construct.cpp (= min_allocator_construct.cpp) | 0/0 | 0/0 | 1 | **DIFF** |

Stdout (all three, case.cpp): `news=1 dels=1 live=0 v=42 s=4 qv=7 alloc_ok=1`.

## DIFF — std::allocator<T>::construct/destroy missing in ftlc's embedded std mirror
- `min_allocator_construct.cpp`: `std::allocator<P> a; P* p = a.allocate(1); a.construct(p, P{9}); int r = p->v; a.destroy(p); a.deallocate(p, 1);`
- gcc 16.2.0 & clang 23.1.7: cc=0, run rc=9, stdout `rv=9` (md5 `582b670e6d9f737bfe1488bda5c2c1ec`).
- ftlc 0.5.5: cc=1 `error: no member function named 'construct' in 'std::allocator<Plain>'`.
- Source: `/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/type_traits.hpp:1524` — `struct allocator` declares only `allocate`, `allocate_at_least`, `deallocate`, no `construct`/`destroy` (C++14 [allocator.members] requires them; removed only in C++20).
- Scope note: N3664 itself is a wording change and its observable program (case.cpp) agrees; the DIFF is the embedded standard-library gap exposed while exercising the allocation feature area.
- Dedup (`dedup-search.txt`): "allocator construct" hits relate to C++23 polymorphic_allocator/allocator-aware containers (#1126/#1091/#1125/#790/#1123), none about `std::allocator::construct` missing. No duplicate.
- Draft: `issue-draft.md`.

**Verdict: DIFF** — gcc=clang accept the valid C++14 code that ftlc rejects.
