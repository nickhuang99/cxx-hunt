# issue-draft — std::exchange: const T& accepted (assignment to const) and non-constexpr in C++14 accepted as constant expression

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++14 -O0` (FTLC_NOCACHE=1)
**Feature**: N3668 std::exchange (C++14)

## Summary
Two acceptance bugs on `std::exchange`:

1. **const object accepted.** `std::exchange(T& obj, U&& v)` assigns `obj = v` inside. Calling it with a `const int` lvalue should deduce `T = const int` and fail to compile (`assignment of read-only reference`). gcc 16.2.0 and clang 23.1.7 reject it; ftlc 0.5.5 compiles it and the const object is left unchanged (prints `r=5 a=5`).
2. **used in a constant expression in C++14.** `std::exchange` is not `constexpr` until C++20 (cppreference: `(constexpr since C++20)`). ftlc's constant evaluator folds the call inside a `constexpr` function at `-std=c++14`, gcc/clang reject.

Note the library implementation of `exchange` in ftlc (`src/rt/prelude/algorithm_more.hpp:629`) is a plain template `T exchange(T& obj, U&& v)` — calling the same user-written template from a `const int` argument *is* rejected by ftlc (`g2`), so the acceptance comes from the builtin/hook handling of `std::exchange`, not from the template.

## Minimal repro 1 — const argument (`min/min_exchange_const.cpp`)
```cpp
#include <utility>
#include <cstdio>
int main() {
    const int a = 5;
    int r = std::exchange(a, 9);   // obj is const int: ill-formed
    std::printf("r=%d a=%d\n", r, a);
    return 0;
}
```
| compiler | compile rc | run output |
|---|---|---|
| gcc 16.2.0 | 1 | — (`error: assignment of read-only reference '__obj'`) |
| clang 23.1.7 | 1 | — (`error: cannot assign to variable '__obj' with const-qualified type 'const int &'`) |
| **ftlc 0.5.5** | **0** | **`r=5 a=5`** |

Copy of a class type (`const std::string s`, `const S s`) is correctly rejected by all three — the difference shows only for scalar T.

## Minimal repro 2 — constexpr in C++14 (`min/min_exchange_constexpr.cpp`)
```cpp
#include <utility>
#include <cstdio>
constexpr int g(int x) { return std::exchange(x, x + 1); }
int main() {
    static_assert(g(4) == 4, "exchange usable in constant expression");
    int a = 1;
    int r = std::exchange(a, a + 1);
    std::printf("r=%d a=%d cv=%d\n", r, a, g(4));
    return 0;
}
```
| compiler | `-std=c++14` | note |
|---|---|---|
| gcc 16.2.0 | cc=1 (`non-constant condition for static assertion`); cc=0 at `-std=c++20` | matches cppreference "constexpr since C++20" |
| clang 23.1.7 | cc=1 | |
| **ftlc 0.5.5** | **cc=0, run=0, `r=1 a=2 cv=4`** | also cc=0 at `-std=c++17` |

Note: ftlc is C++23-by-default for language level; at `-std=c++23` this is expected to compile (gcc/clang also accept at C++20+). The divergence is at `-std=c++14` (and `-std=c++17`), where gcc/clang reject.

## Standard / cppreference reference
- `<utility>/exchange` (local mirror) `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/exchange.html`:
  `template<class T, class U = T> T exchange(T& obj, U&& new_value); (since C++14) (constexpr since C++20)`
- [utility.exchange] / N3668: requires `obj = new_value` to be well-formed, so `T` cannot be const.

## Secondary observation (not part of this issue)
At `-std=c++14` the ftlc `std::get<T>` signature uses `enable_if_t<__ftl_tup_one<T,Ts...>>` (`src/rt/prelude/array_optional.hpp:881`), making SFINAE probes of `std::get<T>` fail on ftlc while gcc/clang (whose static_assert is in the body) succeed — recorded in `cpp14-lib-batch-02/04-n3670-get-by-type/issue-draft.md`.

## Environment
- ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; gcc 16.2.0 (`/mnt/sda1/gccdev/install/bin/g++`); clang 23.1.7 (`/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`, libstdc++-11 headers + `-lm`).
- `-std=c++14 -O0`; ftlc `FTLC_NOCACHE=1`.

## Dedup
GitHub issue search (repo:rysana-os/ftlc), 2026-12-30: `"exchange const reference"` 8 hits (none about this), `"exchange constexpr"` 2 hits (#464, #206 unrelated), `"get_type"` 0 hits; issue #1271 is about `std::exchange` calling base-class virtual operator — unrelated. No existing issue. See `dedup-search.txt`.
