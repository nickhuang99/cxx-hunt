# Issue draft — std::pair is constructible from std::tuple under -std=c++17 (C++23 P2321R2 constructor leaks into C++17)

- **Project**: rysana-os/ftlc
- **Version**: ftlc 0.5.5 (x64-linux); source HEAD `04df8fc49ed8` (per campaign SANDBOX.md)
- **Standard**: `-std=c++17 -O0`
- **Category**: DIFF (gcc 16.2.0 = clang 23.1.7 reject; ftlc accepts)
- **Feature**: 08-pair-tuple-n4387 — Improving std::pair and std::tuple (N4387)

## Summary

Under `-std=c++17`, ftlc accepts construction of `std::pair<T1,T2>` from `std::tuple<U1,U2>`:

```cpp
std::tuple<int, std::string> t(1, "a");
std::pair<int, std::string> p(t);      // accepted by ftlc under -std=c++17, rejected by gcc/clang
```

and correspondingly reports `std::is_constructible<std::pair<int,int>, std::tuple<int,int>>::value == true`
(gcc and clang report `false`).

The tuple→pair constructor was added in **C++23 by P2321R2** ("Add a constructor to `std::pair` from
`std::tuple`"). C++17's `std::pair` (N4387 / [pairs.pair]) has no constructor taking a `std::tuple`,
so this program is ill-formed in C++17. gcc 16.2.0 and clang 23.1.7 (libstdc++ 11, C++17) both
reject it; ftlc compiles and runs it.

ftlc does gate it on the standard in the right direction for C++23 (`-std=c++23` / `-std=c++26`
accepted by both ftlc and gcc), but it is also exposed in `-std=c++17` (and `-std=c++11`, `-std=c++14`;
`-std=c++20` too) — i.e. the C++23 addition is not mode-gated in the C++17-and-below modes.

## Minimal repro

`min_tuple_to_pair.cpp`:

```cpp
#include <tuple>
#include <utility>
#include <string>
#include <cstdio>
int main() {
  std::tuple<int, std::string> t(1, "a");
  std::pair<int, std::string> p(t);
  std::printf("constructed from tuple: %d/%s\n", p.first, p.second.c_str());
  return 0;
}
```

Trait form `neg_is_constructible.cpp`:

```cpp
#include <tuple>
#include <utility>
#include <type_traits>
static_assert(!std::is_constructible<std::pair<int, int>, std::tuple<int, int>>::value,
              "C++17: pair has no constructor from tuple (added C++23 P2321R2)");
int main() { return 0; }
```

## Expected vs actual (`-std=c++17 -O0`)

| compiler | min_tuple_to_pair.cpp | neg_is_constructible.cpp |
|---|---|---|
| g++ 16.2.0 | cc=1 `error: no matching function for call to 'std::pair<int, std::__cxx11::basic_string<char>>::pair(std::tuple<...>&)'` | cc=0 (assert passes) |
| clang 23.1.7 | cc=1 `error: no matching constructor for initialization of 'std::pair<int, std::string>'` | cc=0 (assert passes) |
| ftlc 0.5.5 | cc=0, run=0, `constructed from tuple: 1/a` | cc=1 `static assertion failed: C++17: pair has no constructor from tuple` |

Expected (gcc/clang): compile error for the converting program; trait false.
Actual (ftlc): compiles and runs; trait true.

Mode scan (min_tuple_to_pair.cpp): ftlc `c++11/c++14/c++17/c++20` all cc=0; gcc/clang all cc=1.
`-std=c++23` / `-std=c++26`: ftlc cc=0 and gcc cc=0 (correct activation there).

## Standard / cppreference references

- ISO C++17 [pairs.pair] constructors (N4387 version): overloads taking `piecewise_construct_t`,
  `pair<U1,U2> const&`, `pair<U1,U2>&&` — no `std::tuple` overload.
- P2321R2 (C++23) — "Add a constructor to `std::pair` from `std::tuple`" and the corresponding
  `std::is_constructible` change.
- Local cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/pair/pair.html`
  (constructor list: the tuple overload is marked "since C++23").

## Dedup

Searches against `rysana-os/ftlc` via GitHub search API (authenticated, 2026-12-30) — no existing
issue on this. Details in `dedup-search.txt`. Related-but-different: #1047 (C++23 pair-like
assignment constraints), #184 (closed, `return {k,v}` for std::pair with incomplete member type),
#1178 (initializer_list overload ambiguity), #701 (missing feature-test macros — not this).
No new-issue suppression: this is a new finding → draft for HP review.
