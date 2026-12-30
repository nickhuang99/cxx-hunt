# issue-draft · p2868r3-remove-is-always-equal — ftlc still declares std::allocator<T>::is_always_equal under -std=c++26

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-removed (P2868R3)

## Minimal repro (`min/min.cpp`)
```cpp
#include <memory>
template<class A> concept has_iae = requires { typename A::is_always_equal; };
static_assert(!has_iae<std::allocator<int>>);
int main(){}
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min/min.cpp -o out`

## Observed
| compiler | compile rc | has_iae<std::allocator<int>> |
|---|---|---|
| gcc 16.2.0 | 0 | 0 (removed) |
| clang 23.1.7 | 0 | 0 (removed) |
| ftlc 0.5.5 | 1 | 1 (`static assertion failed`) |

`case.cpp`: ftlc prints `has_iae=1`; gcc/clang print `has_iae=0`. `allocator_traits<...>::is_always_equal == 1` in all
three (correctly kept).

## Expected (standard basis)
ISO C++26 [allocator.members] (P2868R3): `std::allocator<T>::is_always_equal` was deprecated in C++23 and removed in
C++26; `std::allocator_traits<A>::is_always_equal` remains.
cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator.html`

## Dedup
GitHub search `repo:rysana-os/ftlc is_always_equal+allocator` → #1050 (unrelated: move assignment); `author:nickhuang99 is_always_equal` → 0. No known issue.
