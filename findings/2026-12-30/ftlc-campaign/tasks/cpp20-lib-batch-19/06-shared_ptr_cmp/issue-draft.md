# C++20: `shared_ptr` comparison operators accept non-comparable element pointer types (`shared_ptr<int>` vs `shared_ptr<long>`)

**Status**: NEW issue candidate (dedup 0 hits — see `dedup-search.txt`).
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp` in this directory)

```cpp
#include <memory>
int main() {
    auto a = std::make_shared<int>(1);
    auto c = std::make_shared<long>(3);
    return (int)(a == c);
}
```

| compiler | cc | note |
|---|---|---|
| gcc 16.2.0 | 1 | `shared_ptr.h:555: error: comparison between distinct pointer types 'int*' and 'long int*' lacks a cast` |
| clang 23.1.7 (GCC16 libstdc++) | 1 | `shared_ptr.h:555: comparison of distinct pointer types ('element_type *' (aka 'int *') and 'element_type *' (aka 'long *'))` |
| **ftlc 0.5.5** | **0** | accepted; binary runs and exits 0 (`a == c` is false). 同目录 `shared_ptr_cmp_hetero.cpp`（`==`/`<`/`<=>` 一起）输出 `0 1 0` |

`a < c`, `a <=> c`, `a != c`, `a > c`, `a <= c` are likewise accepted by ftlc and rejected by gcc/clang.

## Standard basis

- ISO C++20 [util.smartptr.shared.cmp]/1: `operator==` — `Returns: a.get() == b.get()`; `int* == long*` is
  ill-formed ([expr.eq] requires pointer-convertible types).
- [util.smartptr.shared.cmp]/3: `operator<=>` — `Returns: compare_three_way()(a.get(), b.get())`;
  `std::compare_three_way` requires `three_way_comparable_with<int*, long*>`, which is false.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/operator_cmp.html`.

## Got vs expected

```
expected: ill-formed (gcc/clang both reject)
got:      ftlc compiles, prints 0 1 0 for ==, <, <=>
```

## Root cause (ftlc source)

`src/rt/prelude/memory.hpp:683-690`:

```cpp
template <class T, class U> bool operator==(const shared_ptr<T>& a, const shared_ptr<U>& b) { return a.get() == b.get(); }
template <class T, class U> bool operator<(const shared_ptr<T>& a, const shared_ptr<U>& b) { return (const void*)a.get() < (const void*)b.get(); }
template <class T, class U> strong_ordering operator<=>(const shared_ptr<T>& a, const shared_ptr<U>& b) { return compare_three_way()(a.get(), b.get()); }
```

The templates are unconstrained on `T`/`U` pointer comparability, and ftlc's `compare_three_way()` accepts
`int*` vs `long*` (which libstdc++ rejects via `common_reference`); the `<` template explicitly casts to
`const void*`, which hides the type mismatch.

## Proposed fix

Constrain `operator==`/`operator<=>` per [util.smartptr.shared.cmp] (require the element pointers to be
comparable / `three_way_comparable_with`), and make `compare_three_way` reject unrelated pointer types
(this is the same weakness tracked by #1556's first repro, but here it surfaces through shared_ptr's
operator<=> too).
