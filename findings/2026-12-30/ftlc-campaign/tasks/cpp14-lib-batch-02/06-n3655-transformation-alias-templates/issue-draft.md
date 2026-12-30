# issue-draft — std::make_unsigned/std::make_signed accept float, void, bool (transform-trait aliases N3655)

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++14 -O0` (and checked at `-std=c++17/20/23`) with FTLC_NOCACHE=1
**Feature**: N3655 transformation-trait alias templates (`make_unsigned_t`, `make_signed_t`, …)

## Summary
`std::make_unsigned<T>` / `std::make_signed<T>` are defined only for integral (except bool) and enumeration types; for anything else the program is ill-formed since C++20 (undefined behaviour until C++20, but libstdc++ rejects with an incomplete selector). ftlc's primary templates silently return `T` unchanged for float, bool and void, so `std::make_unsigned_t<float>` is `float`, `std::make_signed_t<bool>` is `bool`, `std::make_signed_t<void>` is `void`. gcc 16.2.0 and clang 23.1.7 reject all of these (also at `-std=c++20/23`).

Source: `src/rt/prelude/type_traits.hpp:238-257`:
```cpp
template <class T, bool = is_enum_v<T>> struct __ftl_mk_sign { using type = T; };
template <class T> struct make_signed : __ftl_mk_sign<T> {};
...
template <class T, bool = is_enum_v<T>> struct __ftl_mk_unsign { using type = T; };
template <class T> struct make_unsigned : __ftl_mk_unsign<T> {};
```
The primary `__ftl_mk_sign/unsign` yields `type = T` for every non-enum type (float, bool, void, arrays, pointers, classes), instead of having no `type`.

## Minimal repro (`min/min_make_unsigned_float.cpp`)
```cpp
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("%zu\n", sizeof(std::make_unsigned_t<float>));   // ill-formed
    return 0;
}
```
| compiler | `-std=c++14` | `-std=c++20/23` | note |
|---|---|---|---|
| gcc 16.2.0 | cc=1 | cc=1 | `invalid use of incomplete type 'class std::__make_unsigned_selector<float>'` |
| clang 23.1.7 | cc=1 | cc=1 | `implicit instantiation of undefined template 'std::__make_unsigned_selector<float>'` |
| **ftlc 0.5.5** | **cc=0, out `4`** | **cc=0** | type = `float` |

Second repro (`min/min_make_signed_bool.cpp`): `std::make_signed_t<bool>` → gcc/clang cc=1, **ftlc cc=0 out `0`** (type = `bool`).
Also observed: `make_signed_t<void>`, `make_unsigned_t<void>` → ftlc cc=0 (`is_same<..., void>` = 1), gcc/clang cc=1.

## Standard reference
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/make_unsigned.html` and `make_signed.html`: "If T is an integral (except bool) or enumeration type, provides the member typedef type … Otherwise the program is ill-formed (since C++20)" (undefined behaviour until C++20).
- [meta.trans.sign] / N3655.

## Environment
- ftlc 0.5.5 (x64-linux) HEAD 04df8fc49ed8; gcc 16.2.0; clang 23.1.7 (libstdc++-11 headers + `-lm`).
- `-std=c++14 -O0`; FTLC_NOCACHE=1.

## Dedup
GitHub issue search (repo:rysana-os/ftlc), 2026-12-30: `"make_unsigned float"` 0, `"make_signed bool"` 0, `"make_unsigned"` 0, `"make_signed"` 0, `"transformation_trait_aliases"` 0. No existing issue. See `dedup-search.txt`.
