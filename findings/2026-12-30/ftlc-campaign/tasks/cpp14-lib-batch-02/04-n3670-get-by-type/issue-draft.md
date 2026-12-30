# issue-draft (candidate, HP to judge) — std::get<T>() SFINAE behaviour differs from gcc/clang

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Flags**: `-std=c++14 -O0` (FTLC_NOCACHE=1)
**Feature**: N3670 addressing tuples by type (`__cpp_lib_tuples_by_type 201304L`)

## Summary
`std::get<T>(tuple)` is specified as "Fails to compile unless the tuple has exactly one element of that type". gcc 16.2.0 / clang 23.1.7 (libstdc++) implement that failure as a `static_assert` inside the function body, so a SFINAE probe (`void_t<decltype(std::get<T>(declval<Tuple&>()))>`) is well-formed and yields `true` for every tuple. ftlc implements the constraint in the *signature* (`enable_if_t<__ftl_tup_one<T, Ts...>>`, `src/rt/prelude/array_optional.hpp:881-886`), so the same probe yields `false` for tuples where the type is absent or duplicated.

Both compilers also reject the direct calls (no matching `get`), so the only observable divergence is in SFINAE / detection contexts. The standard text does not mandate SFINAE-friendliness, so this may be intentional (ftlc's version is arguably more SFINAE-friendly); recorded as a DIFF because gcc = clang ≠ ftlc.

## Minimal repro (`min/min_get_sfinae.cpp`)
```cpp
#include <tuple>
#include <type_traits>
#include <string>
template <class...> struct voider { using type = void; };
template <class... T> using void_t = typename voider<T...>::type;
template <class T, class = void> struct probe : std::false_type {};
template <class T> struct probe<T, void_t<decltype(std::get<double>(std::declval<T&>()))>> : std::true_type {};
int main() {
    using Dup  = std::tuple<int, double, double>;   // double twice -> get<double> must fail
    using None = std::tuple<int, std::string>;      // no double at all
    using One  = std::tuple<int, double>;
    std::printf("one=%d dup=%d none=%d\n", (int)probe<One>::value, (int)probe<Dup>::value, (int)probe<None>::value);
    return 0;
}
```
| compiler | cc | output |
|---|---|---|
| gcc 16.2.0 | 0 | `one=1 dup=1 none=1` |
| clang 23.1.7 | 0 | `one=1 dup=1 none=1` |
| **ftlc 0.5.5** | 0 | **`one=1 dup=0 none=0`** |

Direct calls agree: `std::get<double>(dup)`, `std::get<int>(tuple<int,int>)`, `std::get<double>(tuple<int,string>)` are rejected by all three (cc=1).

## Standard reference
- cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/get.html` (5-8): "Extracts the element of the tuple t whose type is T. Fails to compile unless the tuple has exactly one element of that type."
- [tuple.elem] / N3670.

## Environment
- ftlc 0.5.5 (x64-linux) HEAD 04df8fc49ed8; gcc 16.2.0; clang 23.1.7 (libstdc++-11 headers).
- `-std=c++14 -O0`; FTLC_NOCACHE=1.

## Dedup
`"get<double> sfinae"` 0 hits, `"get_type"` 0, `"tuples_by_type"` 0, `"get<T>"` no matching issue. See `dedup-search.txt`.
