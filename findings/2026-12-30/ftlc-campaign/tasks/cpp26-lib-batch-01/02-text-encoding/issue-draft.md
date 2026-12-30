# issue-draft · 02-text-encoding — ftlc 0.5.5: <text_encoding> / std::text_encoding (P1885R12) is missing

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: missing C++26 feature / rejects-valid
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_text_encoding.cpp`)
```cpp
#include <text_encoding>
int main(){ constexpr auto e = std::text_encoding::literal(); return (int)e.mib(); }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_text_encoding.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 cc=0 run=0 ("mib=106 name=UTF-8 ascii=3 utf8=106 neq=1"); clang 23.1.7 + libstdc++16 headers cc=0 same.
- **ftlc 0.5.5**: ftlc 0.5.5 cc=1: "'std::text_encoding' does not name a type"; __cpp_lib_text_encoding not defined.

## Expected (标准依据)
ISO C++26 [text.encoding] / P1885R12: struct text_encoding in <text_encoding>, with id enum, literal(), environment(), mib(), name(), aliases(), comp-name helpers.

## Dedup
See `dedup-search.txt` in this folder.
