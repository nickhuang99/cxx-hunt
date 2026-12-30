# issue-draft — std::make_reverse_iterator: type mismatch with container rbegin() (KNOWN #32, no new issue)

**Repository**: rysana-os/ftlc · **Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic x86_64 · **Flags**: `-std=c++14 -O0` (FTLC_NOCACHE=1)

## DIFF
`case.cpp` field `tvr`: `std::is_same<decltype(std::make_reverse_iterator(v.end())), decltype(v.rbegin())>`
is 1 on gcc 16.2.0 / clang 23.1.7, 0 on ftlc 0.5.5 (both compile and run fine; values equal).

Minimal repro `min_make_rev_type.cpp`:
```cpp
#include <iterator>
#include <vector>
#include <type_traits>
int main() {
    std::vector<int> v{1, 2, 3};
    static_assert(std::is_same<decltype(std::make_reverse_iterator(v.end())), decltype(v.rbegin())>::value,
                  "make_reverse_iterator(v.end()) must equal v.rbegin() type");
    return 0;
}
```
| compiler | cc | note |
|---|---|---|
| gcc 16.2.0 | 0 | OK |
| clang 23.1.7 | 0 | OK |
| ftlc 0.5.5 | 1 | `error: static assertion failed: make_reverse_iterator(v.end()) must equal v.rbegin() type` |

Cause: `v.rbegin()` returns ftlc's private `__ftl_rev<int>` (`src/rt/prelude/alloc_containers.hpp:1096-1100`,
type_traits.hpp:1559-1560) while `std::make_reverse_iterator` returns `std::reverse_iterator<It>`
(type_traits.hpp:1150). Documented in docs/differences.md:87.

## Dedup / status
Exact duplicate of **#32** item 1 (closed; 0.5.6 note says fixed; still present in 0.5.5). **No new issue.**
0.5.6 stage1 binary (versions/056-stage1-ftlc) compiles this repro cc=0.
