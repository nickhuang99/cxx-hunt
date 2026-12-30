# issue-draft — `static_assert(ai.load() == 0)` silently skipped by ftlc (only a warning)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

P0883R2 makes the default constructor of `std::atomic<T>` `constexpr`, but `std::atomic::load()`
is **not** `constexpr` in C++20 ([atomics.types.operations]). A `static_assert(ai.load() == 0)`
is therefore not an integral constant expression and must be diagnosed as an error by any
conforming compiler. gcc 16.2.0 and clang 23.1.7 both reject it. ftlc 0.5.5 compiles the
program (exit 0) and only prints a warning:

```
warning: static assertion not checked: FTLC cannot evaluate 'ai.load() == 0' [-Wstatic-assert-unchecked]
```

so a false `static_assert` passes silently.

## Reproduction (`repro_min.cpp`)

```cpp
#include <atomic>
constexpr std::atomic<int> ai{};
static_assert(ai.load() == 0);  // atomic::load is not constexpr in C++20
int main() {}
```

## Observed

| Compiler | compile rc | note |
|---|---|---|
| ftlc 0.5.5 | **0** | warning `-Wstatic-assert-unchecked` only |
| gcc 16.2.0 | 1 | `error: non-constant condition for static assertion` / `call to non-'constexpr' function 'std::__atomic_base<int>::load'` |
| clang 23.1.7 | 1 | `error: static assertion expression is not an integral constant expression` |

(The valid parts of P0883R2 — `constexpr std::atomic<int> ai{};` and value-initialization
`std::atomic<int> a{} -> a.load()==0` — work identically in all three; see `case.cpp`.)

## Standard basis

- [atomics.types.operations] `T load(memory_order = memory_order::seq_cst) const volatile noexcept;` — not constexpr in C++20.
- [dcl.pre] / [expr.const] `static_assert` requires a constant expression of type bool.
- cppreference local: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic/load.html` ;
  `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic/atomic.html` (P0883R2 constexpr ctor).

## Dedup / relation to existing issues

Search log: `dedup-search.txt`.
- `static-assert-unchecked` → #925, #926, #1223, #888, #451; `FTLC cannot evaluate static assert` → #410, #888, #926, #1223, #541, #397.
- **Same root-cause family** as #410 (“Some errors in a static_assert condition are ignored, so a false static_assert can pass”), #888, #925, #1223.
- No existing issue mentions this trigger (`atomic::load` in `static_assert`, `P0883R2` → 0 hits).
- **Recommendation**: likely a duplicate of the `static_assert` unchecked-evaluation family — HP may prefer filing as a comment on #410 rather than a new issue.

<!-- ftlc-conformance-055-cpp20lib-b04:17 -->
