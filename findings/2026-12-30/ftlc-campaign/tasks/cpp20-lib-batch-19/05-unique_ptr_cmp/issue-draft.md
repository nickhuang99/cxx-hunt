# C++20: `unique_ptr` comparison operators accept non-comparable pointer types (`unique_ptr<int>` vs `unique_ptr<long>`)

**Status**: NEW issue candidate (dedup 0 hits — see `dedup-search.txt`).
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Minimal repro (`repro_min.cpp` in this directory)

```cpp
#include <memory>
int main() {
    std::unique_ptr<int> a(new int(1));
    std::unique_ptr<long> c(new long(3));
    return (int)(a == c);
}
```

| compiler | cc | note |
|---|---|---|
| gcc 16.2.0 | 1 | `unique_ptr.h:868: error: comparison between distinct pointer types 'int*' and 'long int*' lacks a cast` |
| clang 23.1.7 (GCC16 libstdc++) | 1 | same diagnostic |
| **ftlc 0.5.5** | **0** | accepted; binary runs and exits 0 (`a == c` is false). 同目录 `unique_ptr_cmp_hetero.cpp`（`==`/`<`/`<=>` 一起）输出 `0 1 0` |

Same for `a < c`, `a <=> c`, `a != c`, `a > c`, `a <= c`: ftlc accepts all of them and produces a
pointer-address ordering across unrelated types, while gcc and clang reject each one.

## Standard basis

- ISO C++20 [unique.ptr.special]/3: `operator==` — `Returns: x.get() == y.get()`; comparing `int*` with
  `long*` is ill-formed ([expr.eq] requires pointer-convertible types).
- [unique.ptr.special]/5: `operator<` — `Mandates: unique_ptr<T1,D1>::pointer` is implicitly convertible to
  `CT = common_type_t<pointer1, pointer2>`; `common_type<int*, long*>` does not exist.
- [unique.ptr.special]/11: `operator<=>` — `requires three_way_comparable_with<pointer1, pointer2>`, which is
  false for `int*` and `long*`.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/unique_ptr/operator_cmp.html`.

## Got vs expected

```
expected: ill-formed (gcc/clang both reject)
got:      ftlc compiles, prints 0 1 0 for ==, <, <=>
```

## Root cause (ftlc source)

`src/rt/prelude/memory.hpp:226-228`:

```cpp
template <class T, class D, class U, class E> bool operator==(const unique_ptr<T, D>& a, const unique_ptr<U, E>& b) { return a.get() == b.get(); }
template <class T, class D, class U, class E> bool operator<(const unique_ptr<T, D>& a, const unique_ptr<U, E>& b) { return a.get() < b.get(); }
template <class T, class D, class U, class E> auto operator<=>(const unique_ptr<T, D>& a, const unique_ptr<U, E>& b) { return a.get() <=> b.get(); }
```

None of the three templates is constrained (no `requires` on pointer comparability), and ftlc's built-in
binary `==`/`<` on `int*` vs `long*` is also accepted, so the unconstrained templates instantiate and
silently compare the addresses. Note the same underlying gap exists for plain `int* == long*` expressions.

## Proposed fix

Constrain the three templates per [unique.ptr.special] (e.g. `requires requires(const A& x, const B& y) { x == y; }`,
`requires three_way_comparable_with<pointer1, pointer2>` for `<=>`), or make the pointer built-in operators
reject comparisons between unrelated pointer types (which also fixes `int* == long*`).
