# issue-draft — std::multimap: the 4-argument deduction guide (same family as 03-set-deduction-guides)
#   (InputIt, InputIt, Comp, Alloc) is missing, so `std::set s(v.begin(), v.end(), comp, alloc)`
#   deduces the *iterator* type as Key (gcc/clang deduce set<int, Comp, Alloc>)

## status
NEW — candidate, no duplicate found in GitHub search (see dedup-search.txt). HP to review before filing.

## minimal repro (repro_min.cpp)
```cpp
#include <set>
#include <vector>
#include <functional>
#include <type_traits>
int main() {
    std::vector<int> v{1, 2};
    std::set s(v.begin(), v.end(), std::greater<int>(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(s), std::set<int, std::greater<int>, std::allocator<int>>>);
    return s.size() == 2 ? 0 : 1;
}
```
Also reproduces for `std::multiset` (`08-multiset-deduction-guides/repro_min.cpp`)
and `std::multimap` (`18-multimap-deduction-guides/repro_min.cpp`) — same overload set.

## three-way result (-std=c++17 -O0)
| compiler | compile rc | deduces | note |
|---|---|---|---|
| gcc 16.2.0 | 0 | `std::set<int, std::greater<int>, std::allocator<int>>` | static_assert passes, runs rc=0 |
| clang 23.1.7 | 0 | same as gcc | static_assert passes |
| ftlc 0.5.5 | 1 | `std::set<int*, int*, std::greater<int>>` | `error: variable has incomplete type 'std::set<int*, int*, std::greater<int>>'` |

ftlc error text (verbatim, one line):
```
repro_min.cpp:5:14: error: variable has incomplete type 'std::set<int*, int*, std::greater<int>>'
```
For multimap ftlc deduces `std::multimap<std::pair<int,std::string>*, std::pair<int,std::string>*, std::greater<int>>`.

## standard / cppreference basis
- P0433R2 (C++17) added the associative-container deduction guides; local page
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/set/deduction_guides.html`, guide (1):
  `template<class InputIt, class Comp = std::less<...>, class Alloc = std::allocator<...>>
   set(InputIt, InputIt, Comp = Comp(), Alloc = Alloc()) -> set<iterator_traits<InputIt>::value_type, Comp, Alloc>;`
  Guide (1) has defaulted Comp and Alloc, so the 4-argument call `set(first, last, comp, alloc)`
  MUST deduce `set<value_type, Comp, Alloc>` — not `set<InputIt, InputIt, Comp>`.
- Same guide set on `multiset` and `multimap` pages.

## ftlc root cause (source snapshot 04df8fc49ed8)
`src/rt/prelude/map_set.hpp:1514-1547` defines `__FTL_ASSOC_GUIDES(M, S)` which lists guides for
`S(It, It)`, `S(It, It, C)`, `S(It, It, A)` — but there is **no** `S(It, It, C, A)` guide.
With no 4-parameter guide, overload resolution falls back to the implicitly generated guide from
the class constructors, whose first two parameters are not constrained as InputIt, so the
iterator type leaks into the Key slot and yields `set<int*, int*, std::greater<int>>`.

## version
ftlc 0.5.5 (x64-linux), source snapshot `04df8fc49ed8`; flags `-std=c++17 -O0`, `FTLC_NOCACHE=1`.
