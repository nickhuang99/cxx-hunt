# issue-draft · p2548r6-copyable-function — std::copyable_function is a type alias of std::function in ftlc

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: conformance (type identity; P2548R6)

## Minimal repro (`min/min.cpp`)
```cpp
#include <functional>
#include <type_traits>
static_assert(!std::is_same_v<std::copyable_function<void()>, std::function<void()>>);
int main(){}
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min/min.cpp -o out`

## Observed
| compiler | compile rc | first error |
|---|---|---|
| gcc 16.2.0 | 0 | — |
| clang 23.1.7 | 0 | — |
| ftlc 0.5.5 | 1 | `error: static assertion failed` (std::is_same_v<copyable_function<void()>, std::function<void()>> == true) |

Also in `case.cpp`: `printf("same_as_function=%d", is_same_v<...>)` gcc/clang print 0, ftlc prints 1.
ftlc source `src/front/parser_impl.h:3614` groups `"function" || "move_only_function" || "copyable_function"`,
`src/front/parse_decls.cpp:282` handles S_copyable_function together with S_move_only_function → alias to std::function.

## Expected (standard basis)
ISO C++26 [functional.copyable_function] (P2548R6) defines `std::copyable_function` as a distinct class template
(own `operator()`, `result_type`, swap / operator== with nullptr); it must not be the same type as `std::function`.
cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/copyable_function.html`

## Dedup
GitHub search `repo:rysana-os/ftlc copyable_function` → 0 hits; `author:nickhuang99 copyable_function` → 0 hits. No known issue.
