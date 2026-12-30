# Issue draft (candidate bug — HP must reproduce before filing)

**Title**: `C++23: std::formatter<std::queue/std::stack/std::priority_queue> specializations are missing (std::format("{}", queue) fails; formattable<std::queue<int>,char> == false)`

**Version**: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0`
**Command**: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++23 -O0 repro_min.cpp -o out`

## Summary
C++23 [queue.syn] / [queue.formatter] (P2286R8) declares
`template<class CharT, class T, class Container, class... U> struct formatter<queue<T, Container, U...>, CharT>;`
(and the same for stack / priority_queue, gated on `formattable<Container, CharT>`).
ftlc's embedded library has no such specialization: `src/rt/prelude/format.hpp:418` only defines the primary
`template <class T, class C> struct formatter` (plus pair/tuple specializations at lines 568-569); a search of
`src/rt/prelude/*.hpp` for `formatter<.*queue` returns nothing, and `src/rt/prelude/adaptors.hpp` contains no formatter at all.
So `std::format("{}", q)` fails to compile with `incomplete type 'std::tuple_size<std::queue<int, std::deque<int>>>'`
(falling through to the range/tuple branch of `__ftl_fmt_elems_ok`, format.hpp:633-650), and
`std::formattable<std::queue<int>, char>` (and stack / priority_queue) is `false` while gcc/clang say `true`.

## Minimal repro (repro_min.cpp)
```cpp
#include <format>
#include <queue>
#include <string>
#include <cstdio>
int main() {
    std::queue<int> q;
    q.push(1);
    q.push(2);
    std::string s = std::format("{}", q);
    std::printf("int=[%s]\n", s.c_str());
    return 0;
}
```
## Actual vs expected (`-std=c++23 -O0`)
| compiler | compile rc | output / first error |
|---|---|---|
| gcc 16.2.0 | 0 | run rc=0, `int=[[1, 2]]` (md5 e21ed3cb2aaa3e52b7567463e055d414) |
| clang 23.1.7 (gcc16 headers) | 0 | run rc=0, `int=[[1, 2]]` (same md5) |
| **ftlc 0.5.5** | **1** | `repro_min.cpp:8:21: error: incomplete type 'std::tuple_size<std::queue<int, std::deque<int>>>'` |

Runtime probe of `std::formattable<T, char>` (repro_stack_pq_formattable.cpp):
gcc=clang `stack=1 pq=1 queue=1` vs ftlc `stack=0 pq=0 queue=0`.

Also in case.cpp: `std::format("{}", std::queue<std::string>)` → `[["a", "bb"]]`, empty queue → `[[]]`, and
`std::format("{:>15}", q)` → `[   [1, 3, 2, 4]]` on gcc/clang (md5 ef3069c83b5922bc1d90a140c5fc9625); ftlc rejects case.cpp at line 23.

Root-cause note: the adapter formatter is `formatter<ranges::ref_view<maybe-const-container>, CharT>` (range-formatter path);
ftlc's `range_formatter` exists (format.hpp:571) but no specialization wires queue/stack/priority_queue to it.
10-std-formatter-queue is the same root cause (covered by this issue).

## Standard reference
- ISO C++23 [queue.formatter] / [queue.syn] (P2286R8), local ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/`;
- cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue/formatter.html`.

## Dedup
See dedup-search.txt — no existing issue (only #701, unrelated FTM report).
