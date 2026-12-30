# issue-draft — NEW candidate: guide-less single-size CTAD accepted under -std=c++17

**Title**: C++17: container CTAD accepts a single size argument (`std::deque d(3)` / `std::vector v(3)`) with no matching deduction guide

**Version**: ftlc 0.5.5 (x64-linux)  **Flags**: `-std=c++17 -O0` (FTLC_NOCACHE=1)

### Summary
No C++17 deduction guide for std::vector/deque/list/forward_list takes a single size argument (guides are `(It, It [, Alloc])` and `(initializer_list<T> [, Alloc])`, [container.adaptors]/[sequence.reqmts] + P0433R2). `std::deque d(3);` must be ill-formed (gcc 16.2.0 and clang 23.1.7 reject). ftlc accepts it (cc=0) and deduces `std::deque<int>` (it also accepts `std::vector v(3)`, `std::list l(3)`, `std::forward_list f(3)`; `std::set s(0)` and `std::unordered_map x(0)` are rejected correctly).

### Minimal repro
```cpp
#include <vector>
#include <deque>
#include <list>
#include <forward_list>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector v(3);
    std::deque d(3);
    std::list l(3);
    std::forward_list f(3);
    printf("v=%d d=%d l=%d f=%d\n",
           (int)std::is_same_v<decltype(v), std::vector<int>>,
           (int)std::is_same_v<decltype(d), std::deque<int>>,
           (int)std::is_same_v<decltype(l), std::list<int>>,
           (int)std::is_same_v<decltype(f), std::forward_list<int>>);
    return 0;
}
```
### Actual vs expected (-std=c++17 -O0)
| compiler | compile rc | output |
|---|---|---|
| gcc 16.2.0 | 1 (`class template argument deduction failed`) | n/a |
| clang 23.1.7 (gcc 16 headers) | 1 (`no viable constructor or deduction guide`) | n/a |
| **ftlc 0.5.5** | **0** | `v=1 d=1 l=1 f=1` |

### Standard reference
- C++17 [dcl.type.class.deduct] / P0433R2 deduction guides; cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/deque/deduction_guides.html`, `.../vector/deduction_guides.html`.

### Dedup
- `repo:rysana-os/ftlc deque deduce` -> 0; `CTAD size` -> 4 unrelated (#1351/#810/#1369/#1370); `deduction guide size` -> 6 (none matches).
- Related: #1413 (from_range guide leak, different face — same family of missing C++17 guide constraints).

### Compiler Explorer
(godbolt: gcc 16.2.0 + clang 23.1.8, -std=c++17; gcc is the reference)
