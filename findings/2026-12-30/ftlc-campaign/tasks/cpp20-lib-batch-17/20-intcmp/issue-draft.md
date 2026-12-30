# Follow-up to EXISTING issue #1121 — `std::cmp_equal(1.5, 1)` accepted at `-std=c++20`

**Status**: KNOWN — **#1121** ("C++23: Integer comparison accepts floating-point types despite C++23 mandate"). Same root cause: ftlc's `cmp_*` templates do not enforce integer-only arguments ([utility.intcmp]/1 Mandates). Do NOT open a new issue; comment on #1121 if not already covered (prior batch `cpp20-lib-batch-04/19-p0586r2-safe-integral-comparisons` also drafted a `bool` follow-up comment).

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp`)

```cpp
#include <utility>
int main() { return std::cmp_equal(1.5, 1) ? 0 : 1; }
```

| compiler | compile rc | note |
|---|---|---|
| gcc 16.2.0 | 1 | `bits/intcmp.h:52:59: error: static assertion failed` |
| clang 23.1.7 | 1 | `bits/intcmp.h:52:21: error: static assertion failed due to requirement 'std::integral_constant<bool, false>::value'` |
| **ftlc 0.5.5** | **0** | accepted; run rc=1/0 |

## Standard basis

- ISO C++20 [utility.intcmp]/1: "Mandates: Each of T and U is a signed or unsigned integer type ([basic.fundamental])."
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/intcmp.html` ("It is a compile-time error if either T or U is a non-integer type, a character type, or bool").
