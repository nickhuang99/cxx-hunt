# Issue draft — constexpr std::array::at() out-of-range is constant-folded and the program aborts at runtime (should be a compile error)

- **Project**: rysana-os/ftlc
- **Version**: ftlc 0.5.5 (x64-linux); source HEAD `04df8fc49ed8`
- **Standard**: `-std=c++14 -O0` (same at c++17/c++20/c++23)
- **Category**: DIFF (gcc 16.2.0 = clang 23.1.7 reject; ftlc accepts)
- **Feature**: 05-constexpr-array — constexpr for <array> (N3470)

## Summary

`std::array::at()` is `constexpr` since C++14 (N3470), and when its index is out of range it throws
`std::out_of_range`. A throw makes the expression NOT a core constant expression ([expr.const]/5),
so initialising a `constexpr` variable from `a.at(5)` on a 3-element array must be a compile error.
ftlc accepts the program (cc=0) and then aborts at run time (SIGABRT, rc=-6).

Minimal repro `min_constexpr_array_at_out_of_range.cpp`:

```cpp
#include <array>
constexpr std::array<int, 3> a = {{1, 2, 3}};
constexpr int x = a.at(5);
int main() { return x; }
```

| compiler | compile rc | run |
|---|---|---|
| gcc 16.2.0 | 1 (`call to non-'constexpr' function void std::__throw_out_of_range_fmt(...)`) | not_run |
| clang 23.1.7 | 1 (`constexpr variable 'x' must be initialized by a constant expression`) | not_run |
| ftlc 0.5.5 | **0** | rc=-6, `terminate called after throwing an instance of 'std::out_of_range'`: `array::at: __n (which is 5) >= _Nm (which is 3)` |

In-range `a.at(1)` in a constexpr context works on all three. Indexing with `operator[]`
(`constexpr int x = a[5]`) is rejected by ftlc (diagnostic, rc=1) on the array-out-of-bounds path, so
the gap is specific to `at()`. This closely parallels open issue **#1303** (constexpr
`std::string` out-of-bounds subscript accepted) — same class, different container.

## Expected

Compile-time rejection: the call to `at()` with a bad index is not a constant expression.

## Dedup

See `dedup-search.txt`: `constexpr at out of range` -> #1303 (std::string version, different type),
no array::at hit; `out_of_range constant expression` -> 0; `array::at constant expression` -> only
#399 (closed, P1306). No duplicate → candidate for HP review (may be folded into #1303's family).
