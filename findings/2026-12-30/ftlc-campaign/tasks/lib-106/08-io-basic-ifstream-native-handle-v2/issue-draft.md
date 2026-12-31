# Issue draft — lib-106: std::basic_ifstream::native_handle

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::basic_ifstream::native_handle` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-106/08-io-basic-ifstream-native-handle-v2/case.cpp:4:61: error: no member function named 'native_handle' in 'std::basic_filebuf<char>'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <fstream>
#include <type_traits>
#include <cstdio>
int main(){ using H = decltype(std::declval<std::filebuf>().native_handle());
  std::printf("%d\n", (int)std::is_same_v<H, int>); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#258', '#279', '#412', '#445']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1345 — reference it, do not re-file.
