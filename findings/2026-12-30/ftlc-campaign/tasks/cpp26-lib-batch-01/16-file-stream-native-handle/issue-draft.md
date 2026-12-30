# issue-draft · 16-file-stream-native-handle — ftlc 0.5.5: basic_ifstream/basic_ofstream/basic_filebuf missing P1759R6 native_handle()

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: missing C++26 feature / rejects-valid
**Status**: DRAFT for HP review (HP reproduces before filing)

## Minimal repro (`min_native_handle.cpp`)
```cpp
#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("min_h.txt"); o << "x"; }
  std::ifstream f("min_h.txt");
  auto h = f.native_handle();
  std::printf("ok=%d\n", (int)(h >= 0));
}
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_native_handle.cpp -o out` (gcc: `g++ -std=c++26 -O0`; clang: `clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`)

## Observed
- **gcc 16.2.0**: gcc 16.2.0 cc=0 run=0: f.native_handle() >= 0 for an open ifstream/ofstream.
- **ftlc 0.5.5**: ftlc 0.5.5 cc=1: "no member function named 'native_handle' in 'std::basic_ifstream<char>'"; __cpp_lib_fstream_native_handle undefined.

## Expected (标准依据)
ISO C++26 [fstream] / P1759R6: basic_filebuf, basic_ifstream, basic_ofstream, basic_fstream expose native_handle() and native_handle_type.

## Dedup
See `dedup-search.txt` in this folder.
