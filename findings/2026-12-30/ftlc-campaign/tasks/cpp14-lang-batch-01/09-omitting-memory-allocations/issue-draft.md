# issue draft · std::allocator<T>::construct / destroy missing in ftlc's embedded std mirror (C++14 valid code rejected)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++14 -O0` (also c++17; removed only in C++20)

**Minimal reproducer** (`min_allocator_construct.cpp`):
```cpp
#include <memory>
struct P { int v; };
int main() {
    std::allocator<P> a;
    P* p = a.allocate(1);
    a.construct(p, P{9});
    int r = p->v;
    a.destroy(p);
    a.deallocate(p, 1);
    return r;
}
```
ftlc: cc=1 `error: no member function named 'construct' in 'std::allocator<P>'`.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++14 -O0)**: cc=0, run rc=9, stdout `rv=9` (md5 582b670e6d9f737bfe1488bda5c2c1ec).

**Got (ftlc 0.5.5)**: compile rc=1. Source: `/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/type_traits.hpp:1524` — `template <class T> struct allocator` defines only `allocate`, `allocate_at_least`, `deallocate`; `construct`/`destroy` and the `rebind`/`max_size`/`address` members are absent.

**Standard / cppreference citation**:
- ISO C++14 [allocator.members]: `allocator<T>` provides `construct(U*, Args&&...)` and `destroy(U*)` (removed in C++20, P0619/P0784 era). cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator.html` (construct / destroy, (until C++20)).

**Note on N3664**: "Clarifying Memory Allocation" is a wording-only change; the observable program in `case.cpp` (class-specific new/delete counters, new[]/delete[], placement new, allocator allocate/deallocate) agrees across all three (md5 9bb2ef7469395cdc6d3cf5ce885fb00e). The DIFF surfaced while exercising the allocation feature area is the missing allocator member.

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; see dedup-search.txt):
- `allocator construct` → #1126/#1091/#1125/#790/#60/#1123 (C++23 polymorphic_allocator / allocator-aware containers / unique_ptr), none about `std::allocator::construct` missing; `author:nickhuang99 allocator` → #1250, #1254 unrelated.
- No duplicate.
