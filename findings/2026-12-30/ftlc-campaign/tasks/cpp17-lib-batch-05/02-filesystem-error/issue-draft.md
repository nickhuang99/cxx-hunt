# [draft for HP review] std::filesystem::filesystem_error copy constructor is not noexcept (rejects valid C++17)

Version: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
Standard: -std=c++17 -O0

## Reproducer (probe_noexcept.cpp)

```cpp
#include <filesystem>
#include <type_traits>
static_assert(std::is_nothrow_copy_constructible<std::filesystem::filesystem_error>::value,
              "filesystem_error copy ctor must be noexcept per [fs.class.filesystem.error]");
int main(){ return 0; }
```

## Actual

```
$ FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++17 -O0 probe_noexcept.cpp -o out
probe_noexcept.cpp:7:15: error: static assertion failed: filesystem_error copy ctor must be noexcept per [fs.class.filesystem.error]
1 error   (exit 1)
```

## Expected

gcc 16.2.0: cc=0, run=0, prints `nothrow_copy=1` (md5 281c66c12b43)
clang 23.1.7 (-isystem /usr/include/c++/11 ...): cc=0, run=0, same output
cppreference filesystem_error/filesystem_error.html declares `(4) filesystem_error(const filesystem_error& other) noexcept; (since C++17)`.

## Standard

ISO C++17 [support] 17.9.3/2: "Except where explicitly specified otherwise, each standard library class T that derives from class exception has the following publicly accessible member functions, each of them having a non-throwing exception specification: (2.2) copy constructor (2.3) copy assignment operator". `filesystem_error` derives from `system_error` -> `runtime_error` -> `exception`.
Also [fs.class.filesystem.error.members] gives the cppreference (4) copy constructor `noexcept`; cppreference Notes: "Because copying std::filesystem::filesystem_error is not permitted to throw exceptions, the explanatory string is typically stored internally in a separately-allocated reference-counted storage."

## Root cause (source)

src/rt/prelude/filesystem.hpp:351 `class filesystem_error : public system_error` declares only the three (what, ec)/(what, p1, ec)/(what, p1, p2, ec) constructors; no copy constructor is declared, so the implicit one is defaulted: copying members `path __p1, __p2` (path copy is not noexcept: std::string member) and base system_error makes it potentially-throwing. Probe: `is_nothrow_copy_constructible<system_error>==1` in ftlc while `filesystem_error==0` (gcc: both 1).

## Dedup

See dedup-search.txt — 6 GitHub issue search queries all total_count=0. Not a duplicate.

## Impact

Code that relies on standard-guaranteed non-throwing copy of exception objects (`static_assert(std::is_nothrow_copy_constructible_v<...>)`, noexcept contexts copying a filesystem_error, std::exception_ptr factories) fails to compile on ftlc under -std=c++17.
