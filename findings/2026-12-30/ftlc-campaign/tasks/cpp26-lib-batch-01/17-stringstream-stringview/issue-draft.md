# issue-draft · 17-stringstream-stringview — ftlc 0.5.5: std::stringbuf / stringstream missing P2495R3 std::string_view constructors

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: missing C++26 feature / rejects-valid
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_stringbuf_sv.cpp`)
```cpp
#include <sstream>
#include <string_view>
int main(){ std::stringbuf sb{std::string_view("xy")}; return (int)sb.str().size() - 2; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_stringbuf_sv.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 cc=0 run=0: std::stringbuf sb{std::string_view("xy")} works, sb.str() == "xy".
- **ftlc 0.5.5**: ftlc 0.5.5 cc=1: "no matching constructor for call to 'std::stringbuf(std::string_view)'"; __cpp_lib_sstream_from_string_view undefined.

## Expected (标准依据)
ISO C++26 [stringbuf.cons] / P2495R3: basic_stringbuf has explicit constructors taking basic_string_view<CharT,Traits> (with openmode).

## Dedup
See `dedup-search.txt` in this folder.
