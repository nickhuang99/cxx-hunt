# issue-draft · 15-std-span — ftlc accepts std::span<int,2> constructed from int[3] (extent-mismatch constraint not enforced)

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-ill-formed (false negative in diagnostics)

## Minimal repro (`min_span_extent.cpp`)
```cpp
#include <span>
int main() { int a[3] = {1, 2, 3}; std::span<int, 2> s(a); (void)s; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_span_extent.cpp -o out` (gcc: `-std=c++20 -O0`; clang: `-std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
| compiler | compile rc | run rc | first error / output |
|---|---|---|---|
| gcc 16.2.0 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/15-std-span/min_span_extent.cpp:2:57: error |
| clang 23.1.7 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/15-std-span/min_span_extent.cpp:2:54: error |
| ftlc 0.5.5 | 0 | 0 | (no output) |

## Expected (标准依据)
ISO C++20 [span.cons]: the range constructor of std::span<T, Extent> requires (Extent == dynamic_extent || Extent == N) when built from a contiguous range of size N. Constructing span<int,2> from int[3] is ill-formed; cppreference container/span/constructor states the requirement and gcc/clang answer std::is_constructible_v<std::span<int,2>, int(&)[3]> == false.

## Why this is a bug
ftlc 0.5.5 compiles and runs it (cc=0, run=0); at run time s.size()==2 — the array is silently truncated. gcc 16.2.0 rejects (`no matching function for call to std::span<int,2>::span(int [3])`); clang 23.1.7 rejects (`no matching constructor for initialization of std::span<int,2>`). ftlc's own std::is_constructible_v<std::span<int,2>, int(&)[3]> answers 0 — the trait says false while the constructor is accepted.

## Likely root cause
The prelude std::span constructor constraint checks only that the source is a contiguous range, not that its static size equals the fixed Extent; a mismatched extent is silently accepted and truncated.

## Dedup
See `dedup-search.txt` in this folder (local snapshot of all 1274 issues searched, plus GitHub search API on both routes repo:rysana-os/ftlc and author:nickhuang99).
