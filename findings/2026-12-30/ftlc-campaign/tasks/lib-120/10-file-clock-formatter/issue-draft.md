# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++20: std::formatter<std::chrono::file_time> — std::formatter<chrono::file_time> prints epoch-based 1970-01-01 instead of the file_clock epoch offset (gcc/clang print 2174-01-01)
**Version**: ftlc 0.5.9 (x64-linux official)  /  gcc 16.2.0  /  clang 22.1.8
**Flags**: -std=c++20 -O0 (FTLC_NOCACHE=1)

## Minimal repro (repro_min.cpp)

```cpp
#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::file_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::string s = std::format("{:%Y-%m-%d}", t);
  std::printf("%s\n", s.c_str()); }
```

## Observed (result.txt)

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=2be3deb25e2f out='2174-01-01\n'
run clang rc=0 md5=2be3deb25e2f out='2174-01-01\n'
run ftlc  rc=0 md5=24961e26c00c out='1970-01-01\n'
```

## Dedup

see dedup-search.txt

