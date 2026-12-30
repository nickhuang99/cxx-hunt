# C++20: `std::strong_ordering s = std::partial_ordering::unordered;` accepted (partial->strong conversion; sibling of #1295)

**Status**: NEW sibling of open **#1295** (`partial_ordering -> weak_ordering` accepted). Same family: the comparison-category types are too freely convertible. Suggest adding this pair to #1295 or filing alongside 05's draft.

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp`)

```cpp
#include <compare>
int main() {
  std::strong_ordering s = std::partial_ordering::unordered;
  (void)s; return 0;
}
```

| compiler | compile rc | note |
|---|---|---|
| gcc 16.2.0 | 1 | `conversion from 'const std::partial_ordering' to non-scalar type 'strong_ordering' requested` |
| clang 23.1.7 | 1 | `no viable conversion from 'const partial_ordering' to 'std::strong_ordering'` |
| **ftlc 0.5.5** | **0** | accepted |

## Standard basis

- ISO C++20 [cmp.categories]: only strong->weak, strong->partial, weak->partial implicit conversions exist.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/compare/strong_ordering.html` ("strong_ordering is the strongest ... not implicitly-convertible from any other category").
