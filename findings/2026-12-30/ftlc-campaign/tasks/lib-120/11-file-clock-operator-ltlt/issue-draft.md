# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++20: std::chrono::operator<<(file_time) — chrono::operator<<(file_time) prints epoch-based 1970-01-01 instead of the file_clock epoch offset
**Version**: ftlc 0.5.9 (x64-linux official)  /  gcc 16.2.0  /  clang 22.1.8
**Flags**: -std=c++20 -O0 (FTLC_NOCACHE=1)

## Minimal repro (repro_min.cpp)

```cpp
#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::file_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }
```

## Observed (result.txt)

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=baf85897655d out='2174-01-01 00:01:40\n'
run clang rc=0 md5=baf85897655d out='2174-01-01 00:01:40\n'
run ftlc  rc=0 md5=546ee30c785a out='1970-01-01 00:01:40\n'
```

## Dedup

see dedup-search.txt

