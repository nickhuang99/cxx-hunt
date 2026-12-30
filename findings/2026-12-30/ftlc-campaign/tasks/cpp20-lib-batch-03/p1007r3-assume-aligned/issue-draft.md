# issue-draft · P1007R3 — std::assume_aligned<N> missing the "N is a power of two" Mandates check

**Title**: std::assume_aligned<N> accepts a non-power-of-two N (missing Mandates static_assert)
**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Standard**: `-std=c++20 -O0`
**Severity**: accepts-ill-formed (missing Mandates check)

## Minimal repro
```cpp
#include <memory>
int main() { int x = 1; int* p = std::assume_aligned<3>(&x); return *p; }
```
(also `<0>` and `<6>`; full repro in `neg_align3.cpp`)

## Observed
| compiler | compile rc | run rc | note |
|---|---|---|---|
| gcc 16.2.0 | 1 | - | `bits/align.h:92: static assertion failed` (has_single_bit(N)) |
| clang 23.1.7 | 1 | - | `static assertion failed due to requirement 'std::has_single_bit(3UL)'` |
| ftlc 0.5.5 | 0 | 1 | compiles silently, binary runs (exit 1 = *p) |

## Expected
ISO draft `ptr.align.html` (N4950 / cxx-2026-12-02) [ptr.align] §5:
`Mandates: N is a power of two.` — a Mandates violation is ill-formed (diagnostic required).
libstdc++ implements it as `static_assert(std::has_single_bit(N))` in `bits/align.h:92`.
ftlc's `std::assume_aligned` (in the prelude) has no such check on the template argument.

## Impact
`std::assume_aligned<N>` with a non-power-of-two N should be rejected; ftlc accepts it and later
may propagate an invalid alignment assumption to codegen.
