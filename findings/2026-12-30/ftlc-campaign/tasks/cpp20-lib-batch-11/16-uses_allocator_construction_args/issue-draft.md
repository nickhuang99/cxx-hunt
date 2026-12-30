# issue-draft — C++20 P0591R4: uses-allocator construction with `std::scoped_allocator_adaptor` rejected for `std::string`

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic (x86_64)
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Feature area**: P0591R4 `uses_allocator_construction_args` / `make_obj_using_allocator` / `uninitialized_construct_using_allocator` (cppreference `cpp/memory/uses_allocator_construction_args`, `cpp/memory/make_obj_using_allocator`, `cpp/memory/uninitialized_construct_using_allocator`; ISO [allocator.uses.construction], [string.cons])

## Summary

`std::scoped_allocator_adaptor<Outer>` is the canonical consumer of uses-allocator
construction (it is the type P0591R4 exists to serve; it publicly derives from `Outer`,
here `std::allocator<char>`, so it converts to `const std::allocator<char>&`).
Consuming it with `std::string`'s allocator-extended constructors — which is what
`make_obj_using_allocator<std::string>` / `uninitialized_construct_using_allocator`
forward to — is accepted by gcc 16.2.0 and clang 23.1.7 and works at runtime.
ftlc 0.5.5 rejects it at compile time.

The embedded prelude already declares the constructor
(`src/rt/prelude/alloc_containers.hpp:1396`: `__ftl_astring(const C* s, const A& a = A())`),
so this is a front-end specialisation gap rather than a missing library type.

## Reproduction (`repro_min.cpp`)

```cpp
#include <memory>
#include <scoped_allocator>
#include <string>
int main() {
    std::scoped_allocator_adaptor<std::allocator<char>> sa;
    std::string s("hi", sa);
    return s.size() == 2 ? 0 : 1;
}
```

```sh
FTLC_NOCACHE=1 ftlc -std=c++20 -O0 repro_min.cpp -o f
g++ -std=c++20 -O0 repro_min.cpp -o g          # gcc 16.2.0 (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
clang-23 -std=c++20 -O0 -nostdinc++ \
  -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 \
  -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu \
  -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward \
  repro_min.cpp -o c -L/mnt/sda1/gccdev/install/lib64 -lstdc++
```

## Observed

| Compiler | compile rc | run rc | output |
|---|---|---|---|
| ftlc 0.5.5 | **1** | — | `no matching function for call to '__ftl_range_assign(std::string, const char[3], std::scoped_allocator_adaptor<std::allocator<char>>)'` (1 error) |
| gcc 16.2.0 | 0 | 0 | (no output) |
| clang 23.1.7 (libstdc++ 16.2 headers) | 0 | 0 | (no output) |

First ftlc line:
`repro_min.cpp:8:17: error: no matching function for call to '__ftl_range_assign(std::string, const char[3], std::scoped_allocator_adaptor<std::allocator<char>>)'`

Also reproduces with a plain derived allocator (`struct MyAlloc : std::allocator<char> {}; std::string s(a);`)
and with the full P0591R4 trio (`std::uses_allocator_construction_args<std::string>(sa, "hi")`
→ `construct_at` fails; `make_obj_using_allocator<std::string>(sa, "hi")` fails; 
`uninitialized_construct_using_allocator(p, sa, "hi")` fails), while the same calls with
`std::allocator<char>` succeed on all three compilers (batch-11 cases 16/17/18).

## Standard basis

- ISO [string.cons] / cppreference `cpp/string/basic_string/basic_string`: `basic_string(const T& t, const Allocator& a)` (since C++17) and `basic_string(const CharT*, const Allocator&)`.
- ISO [allocator.uses.construction] / P0591R4: `scoped_allocator_adaptor<Outer, Inner...>` publicly derives from `Outer` (`cpp/memory/scoped_allocator_adaptor`); its `construct()` and the P0591R4 helpers must be able to pass it where `const Allocator&` is expected.

## Suspected source

`src/front/parse_init.cpp:77-84` — `drop_string_allocator()` pops a trailing argument only
when `lib_tmpl(a, "allocator")` (the `std::allocator` template itself). A derived allocator
(`scoped_allocator_adaptor`, `MyAlloc`) is not recognised; the two-argument call then reaches
`string_ctor2` (:133) → `__ftl_range_assign` (:194) and fails to match. Allowing a class
convertible to `std::allocator<CharT>` (or the `const A&` constructor hook the prelude already
has) to be treated as the allocator argument fixes it.

## Dedup

Search log: `dedup-search.txt` — 6 GitHub search queries, total 0 for the uses-allocator
terms; `to_address` hits only known #701. No existing issue; **new issue**.

<!-- ftlc-conformance-055-cpp20lib-b11:P0591R4 -->
