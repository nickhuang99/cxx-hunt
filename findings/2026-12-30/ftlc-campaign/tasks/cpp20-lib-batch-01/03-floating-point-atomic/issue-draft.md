# issue-draft · 03-floating-point-atomic — ftlc accepts std::atomic<double> *= 2.0 (operator*= is not part of [atomics.types.float])

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-ill-formed (false negative in diagnostics)

## Minimal repro (`min_atomic_mul.cpp`)
```cpp
#include <atomic>
int main() { std::atomic<double> d(1.0); d *= 2.0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_atomic_mul.cpp -o out` (gcc: `-std=c++20 -O0`; clang: `-std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
| compiler | compile rc | run rc | first error / output |
|---|---|---|---|
| gcc 16.2.0 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/03-floating-point-atomic/min_atomic_mul.cpp |
| clang 23.1.7 | 1 | None | /home/nick/workspace/01a2c4f9-d3e1-7727-9652-8a4703164128/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-01/03-floating-point-atomic/min_atomic_mul.cpp |
| ftlc 0.5.5 | 0 | 0 | (no output) |

## Expected (标准依据)
ISO C++20 [atomics.types.float] (P0020R6) specifies ONLY fetch_add, fetch_sub, operator+=, operator-=, operator++/-- and the load/store/exchange/CAS set for atomic<floating-point>. There is NO operator*= or operator/= on std::atomic<float>/<double>; cppreference atomic.html lists the same member set.

## Why this is a bug
ftlc 0.5.5 compiles and runs it (cc=0, run=0). gcc 16.2.0 rejects: `no match for operator*= (operand types are std::atomic<double> and double)`; clang 23.1.7 rejects: `no viable overloaded *=`. ftlc accepts `d *= 2.0` and `d /= 2.0`; the legitimate `d += 2.0` / `d -= 0.5` are accepted by all three.

## Likely root cause
The prelude atomic template for floating-point types synthesises generic compound-assignment operators instead of the exact [atomics.types.float] set {+=, -=}.

## Dedup
See `dedup-search.txt` in this folder (local snapshot of all 1274 issues searched, plus GitHub search API on both routes repo:rysana-os/ftlc and author:nickhuang99).
