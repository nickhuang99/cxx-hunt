# issue-draft — C++20 P0408R7: `basic_stringbuf<char>` specialization lacks the `(basic_stringbuf&&, const Allocator&)` constructor

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)

## Summary

P0408R7 (C++20) adds the allocator-extended move constructor
`basic_stringbuf(basic_stringbuf&& rhs, const Allocator& a)` to `std::basic_stringbuf`
(cppreference `cpp/io/basic_stringbuf/basic_stringbuf` overload (14), "(since C++20)";
ISO C++20 [stringbuf.cons]).

ftlc's embedded library mirror has this constructor only on the *primary template*
(`src/rt/prelude/iostream.hpp:1447`: `basic_stringbuf(basic_stringbuf&& o, const A& a)`),
but the explicit specialization `basic_stringbuf<char, char_traits<char>, allocator<char>>`
at `src/rt/prelude/iostream.hpp:1548` (which is what `std::stringbuf` resolves to) does NOT
declare it — it only has `basic_stringbuf(basic_stringbuf&& o)` (:1565).
Overload resolution on the specialization then fails and ftlc rejects the program while
gcc 16.2.0 and clang 23.1.7 accept it.

## Reproduction (`repro_min.cpp`)

```cpp
#include <sstream>
#include <string>
int main() {
    std::stringbuf a;
    a.str("abc");
    std::stringbuf b(std::move(a), std::allocator<char>());
    return b.str() == "abc" ? 0 : 2;
}
```

```sh
FTLC_NOCACHE=1 ftlc -std=c++20 -O0 repro_min.cpp -o f
g++ -std=c++20 -O0 repro_min.cpp -o g          # gcc 16.2.0 (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
clang-23 -std=c++20 -O0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 \
  -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu \
  repro_min.cpp -o c -L/mnt/sda1/gccdev/install/lib64 -lstdc++
```

## Observed

| Compiler | compile rc | run rc | output |
|---|---|---|---|
| ftlc 0.5.5 | **1** | — | `error: no matching constructor for call to 'std::stringbuf(std::stringbuf, std::allocator<char>)'` (1 error) |
| gcc 16.2.0 | 0 | 0 | (no output) |
| clang 23.1.7 (libstdc++ 16.2 headers) | 0 | 0 | (no output) |

First ftlc line:
`<path>/repro_min.cpp:6:20: error: no matching constructor for call to 'std::stringbuf(std::stringbuf, std::allocator<char>)'`

## Standard basis

- [stringbuf.cons] (ISO C++20) / cppreference `cpp/io/basic_stringbuf/basic_stringbuf`, overload (14): `basic_stringbuf(basic_stringbuf&& rhs, const Allocator& a); (since C++20)`.
- Local mirror: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_stringbuf/basic_stringbuf.html`.

## Suspected source

`src/rt/prelude/iostream.hpp:1548-1660` — `template<> class basic_stringbuf<char, char_traits<char>, allocator<char>>`
has `basic_stringbuf(basic_stringbuf&& o)` (:1565) but no `basic_stringbuf(basic_stringbuf&&, const allocator_type&)`.
The generic template at :1447 does have it (`basic_stringbuf(basic_stringbuf&& o, const A& a)`), so adding the same overload
(+ update of `__a`) to the specialization fixes it.

## Dedup

Search log: `dedup-search.txt` — 8 GitHub search queries, all total 0; own issue list (#1211..#1297, 70 issues) has none about basic_stringbuf. New issue.

<!-- ftlc-conformance-055-cpp20lib-b04:03 -->
