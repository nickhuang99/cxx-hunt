# issue-draft · 09-compare-three-way — ftlc accepts std::partial_ordering -> std::weak_ordering implicit conversion

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-ill-formed (false negative in diagnostics)

## Minimal repro (`min_partial_to_weak.cpp`)
```cpp
#include <compare>
int main() { std::weak_ordering w = std::partial_ordering::less; (void)w; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_partial_to_weak.cpp -o out` (gcc: `-std=c++20 -O0`; clang: `-std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
| compiler | compile rc | run rc | first error / output |
|---|---|---|---|
| gcc 16.2.0 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/09-compare-three-way/min_partial_to_weak.cp |
| clang 23.1.7 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/09-compare-three-way/min_partial_to_weak.cp |
| ftlc 0.5.5 | 0 | 0 | (no output) |

## Expected (标准依据)
ISO C++20 [cmp.categories] defines the comparison category types with ONLY these conversions: strong_ordering -> weak_ordering, strong_ordering -> partial_ordering, weak_ordering -> partial_ordering. There is NO partial_ordering -> weak_ordering (nor weak/partial -> strong). cppreference utility/compare/weak_ordering + partial_ordering list only those.

## Why this is a bug
ftlc 0.5.5 compiles and runs it (cc=0, run=0). gcc 16.2.0 rejects (`conversion from const std::partial_ordering to non-scalar type weak_ordering requested`); clang 23.1.7 rejects (`no viable conversion from partial_ordering to std::weak_ordering`). ftlc's own std::is_convertible_v<std::partial_ordering,std::weak_ordering> and std::is_constructible_v<std::weak_ordering,std::partial_ordering> both answer 0 — self-inconsistent. weak->strong and partial->strong are also accepted by ftlc but rejected by gcc/clang; strong->weak, strong->partial and weak->partial are accepted by all three.

## Likely root cause
The prelude comparison-category classes probably share a common representation so construction/conversion between any two succeeds in semantic analysis, while the __is_convertible/__is_constructible traits consult the declared constructors and answer correctly.

## Dedup
See `dedup-search.txt` in this folder (local snapshot of all 1274 issues searched, plus GitHub search API on both routes repo:rysana-os/ftlc and author:nickhuang99).
