# issue-draft · 18-bitset-stringview — ftlc 0.5.5: std::bitset missing P2697R1 std::string_view constructors (the __cpp_lib_bitset macro is 202306L but the ctor is absent)

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: missing C++26 feature (advertised by __cpp_lib_bitset=202306L) / rejects-valid
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_bitset_sv.cpp`)
```cpp
#include <bitset>
#include <string_view>
int main(){ std::bitset<8> b{std::string_view("10101010")}; return (int)b.count() - 4; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_bitset_sv.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 cc=0 run=0: std::bitset<8> b{std::string_view("10101010")} -> count=4; invalid char throws std::invalid_argument.
- **ftlc 0.5.5**: ftlc 0.5.5 cc=1: "no matching constructor for call to 'std::bitset<8>(std::string_view)'" although __cpp_lib_bitset=202306L.

## Expected (标准依据)
ISO C++26 [bitset.cons] / P2697R1: template<class charT, class traits> explicit constexpr bitset(basic_string_view<charT, traits> str, size_t pos = 0, size_t n = npos, charT zero = charT(0), charT one = charT(1));

## Dedup
See `dedup-search.txt` in this folder.
