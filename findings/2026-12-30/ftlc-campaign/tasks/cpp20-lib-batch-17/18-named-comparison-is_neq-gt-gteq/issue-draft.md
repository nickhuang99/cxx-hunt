# C++20: `std::is_gt(1)` / `is_neq` / `is_gteq` accept non-ordering arguments

**Status**: SAME root cause as `05-strong_ordering/issue-draft.md` and `17-named-comparison-is_eq-lt-lteq/issue-draft.md`. Fold into the single new issue.

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp`)

```cpp
#include <compare>
#include <cstdio>
int main() { std::printf("%d\n", (int)std::is_gt(1)); return 0; }
```

| compiler | compile rc |
|---|---|
| gcc 16.2.0 | 1 (`could not convert '1' from 'int' to 'std::partial_ordering'`) |
| clang 23.1.7 | 1 (`no matching function for call to 'is_gt'`) |
| **ftlc 0.5.5** | **0** (accepted; prints `0`) |

## Standard basis

- ISO C++20 [cmp.categories]: `is_gt(partial_ordering cmp)`; an `int` argument is ill-formed.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/named_comparison_functions.html`.
