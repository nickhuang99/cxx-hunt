# issue-draft · 03-to-string-format — ftlc 0.5.5: std::to_string(double) still uses printf %f instead of P2587R3 std::format("{}")

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: C++26 conformance gap (old C++11 output format)
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_to_string.cpp`)
```cpp
#include <string>
#include <cstdio>
int main(){ std::printf("%s\n", std::to_string(0.1).c_str()); }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_to_string.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0: std::to_string(0.1) == "0.1", std::to_string(3.0) == "3", std::to_string(1e20) == "1e+20".
- **ftlc 0.5.5**: ftlc 0.5.5: std::to_string(0.1) == "0.100000", std::to_string(3.0) == "3.000000", std::to_string(1e20) == "100000000000000000000.000000"; __cpp_lib_to_string undefined.

## Expected (标准依据)
ISO C++26 [string.conversions] / P2587R3: returns std::format("{}", val) for the floating-point overloads.

## Dedup
See `dedup-search.txt` in this folder.
