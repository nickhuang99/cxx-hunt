# issue-draft — C++14 function objects: typed std::X<T> specializations lack the member typedefs required by the C++14 standard

- **Repository**: rysana-os/ftlc
- **Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
- **Host**: Linux 5.15.0-185-generic, x86_64
- **Flags**: `-std=c++14 -O0` (FTLC_NOCACHE=1)
- **Category**: DIFF (gcc 16.2.0 = clang 23.1.7 accept; ftlc 0.5.5 rejects / probes report `has_* = 0`)
- **Features**: N3421 transparent operator function objects (C++14) — the typed primary templates
  from the same C++14 `[function.objects]` clause: `plus, minus, multiplies, divides, modulus, negate,
  bit_and, bit_or, bit_xor, bit_not, equal_to, not_equal_to, greater, less, greater_equal, less_equal,
  logical_and` (18 functors; `negate` / `bit_not` are the unary ones).

## Summary

In C++14 the typed function object specializations `std::plus<int>`, `std::less<int>`, etc. publicly
inherit `std::binary_function<T, T, T>` (or `std::unary_function<T, T>` for the unary ones), so they expose the
member types `first_argument_type`, `second_argument_type` and `result_type` (unary: `argument_type`,
`result_type`). cppreference `utility/functional/plus.html` (local mirror
`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/plus.html`) lists them under **Member types**:
`result_type`, `first_argument_type`, `second_argument_type` — *deprecated in C++17, removed in C++20*; in
`-std=c++14` they are required.

ftlc's embedded prelude defines the typed primaries with no base class and no typedefs
(`src/rt/prelude/utility.hpp:187-263`), so any C++14 code that names these typedefs fails to compile.
gcc 16.2.0 and clang 23.1.7 (libstdc++ 11) both accept it.

Min repro (each dir has its own `min/min_member_typedef.cpp`); the plus form:

```cpp
// min repro — std::plus<int>::first_argument_type
#include <functional>
using T = std::plus<int>::first_argument_type;
int main() { T x = 1; (void)x; return 0; }
```

| compiler | compile rc | diagnostic / output |
|---|---|---|
| gcc 16.2.0 `-std=c++14` | 0 | — (accepts; also accepts at -std=c++17 / c++20 as an extension) |
| clang 23.1.7 `-std=c++14` | 0 | — |
| **ftlc 0.5.5 `-std=c++14`** | **1** | `error: no type named 'first_argument_type' in 'std::plus<int>'` |

Unary form (`min_u.cpp`): `std::negate<int>::argument_type`:
gcc=0, clang=0, ftlc=1 → `error: no type named 'argument_type' in 'std::negate<int>'`.

## Observed across the 18 functors (probe_member_typedefs.cpp, one per feature dir)

| functor | gcc/clang | ftlc |
|---|---|---|
| plus, minus, multiplies, divides, modulus, bit_and, bit_or, bit_xor, bit_not, equal_to, not_equal_to, greater, less, greater_equal, less_equal, logical_and | first_argument_type=1 second_argument_type=1 result_type=1 | 0 0 0 |
| negate, bit_not (unary) | argument_type=1 result_type=1 | 0 0 |

(The 18 dirs of this batch each carry the same probe for its own functor; `negate`, `bit_not` are unary.)

Note that the *transparent* `X<void>` specializations in ftlc DO have `is_transparent` and the correct
deduced `operator()`, and the primary `operator()` itself works and is `constexpr` — the defect is limited to
the three/four member typedefs.

Also note a naive `static_assert(std::is_same<std::less<int>::first_argument_type, int>::value, ...)` inside
ftlc does NOT diagnose (the missing nested type is dropped in a static_assert condition — same class as #410),
so a runtime/typedef-alias use is the reliable repro (the min repro above).

## Root cause candidate

`src/rt/prelude/utility.hpp:187-263` — every typed primary is
```cpp
template <class T = void> struct plus {
  T operator()(const T& a, const T& b) const { return a + b; }
};
```
No `binary_function`/`unary_function` base (or inline `typedef`s) and no `first_argument_type` etc.
libstdc++ 11 has `struct plus : public binary_function<_Tp, _Tp, _Tp>` (`/usr/include/c++/11/bits/stl_function.h:180`).

## Standard reference
- C++14 `[arithmetic.operations]` / `[comparisons]` / `[bitwise.operations]` / `[logical.operations]` —
  class template synopsis and the "Member types" tables on cppreference (local mirror paths listed per feature
  verdict.md).
- C++17 deprecated / C++20 removed the adapted-function-object helpers ([depr.function.objects]); in C++14
  they are normative.
- ISO draft (C++23 snapshot) local mirror: `/mnt/sda3/diabloforum/cxx-2026-12-02/arithmetic.operations.plus.html`
  shows the C++23 form (no typedefs at all — that is where the typedefs are gone).

## Dedup
See `dedup-search.txt` — 0 hits for first_argument_type / second_argument_type / argument_type / binary_function.
Closest: #1253 (noexcept on prelude functors), #1554, #1555 (operator() conversion) — different defects.
