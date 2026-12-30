# issue-draft · 01-charconv-to-chars-result — ftlc 0.5.5: <charconv> missing P2497R0 to_chars_result/from_chars_result operator bool()

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: missing C++26 feature / rejects-valid
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_bool.cpp`)
```cpp
#include <charconv>
int main(){ char b[8]; auto r = std::to_chars(b, b+8, 7); bool ok = (bool)r; (void)ok; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_bool.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 cc=0 run=0 ("trunc=0 ec=75 / num=1 len=2 val=42"); clang 23.1.7 with libstdc++16 headers same.
- **ftlc 0.5.5**: ftlc 0.5.5 cc=1: "cannot convert 'std::to_chars_result' to 'bool'" (also from_chars_result); __cpp_lib_to_chars=201611L.

## Expected (标准依据)
ISO C++26 [utility.to.chars.result] / P2497R0: to_chars_result and from_chars_result have `explicit operator bool() const noexcept;` returning ec == errc{}. ftlc does not have it.

## Dedup
See `dedup-search.txt` in this folder.
