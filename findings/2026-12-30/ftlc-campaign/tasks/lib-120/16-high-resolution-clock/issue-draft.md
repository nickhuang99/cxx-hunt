# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++20: std::chrono::high_resolution_clock — chrono::high_resolution_clock::is_steady is true in ftlc but false in gcc/clang (alias of system_clock per [time.clock], must not be steady if it has to_sys)
**Version**: ftlc 0.5.9 (x64-linux official)  /  gcc 16.2.0  /  clang 22.1.8
**Flags**: -std=c++20 -O0 (FTLC_NOCACHE=1)

## Minimal repro (repro_min.cpp)

```cpp
#include <chrono>
#include <cstdio>
int main(){ using C = std::chrono::high_resolution_clock;
  auto a = C::now(); auto b = C::now();
  std::printf("%d %d\n", (int)(b >= a), (int)C::is_steady); }
```

## Observed (result.txt)

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=fa1c53cfad89 out='1 0\n'
run clang rc=0 md5=fa1c53cfad89 out='1 0\n'
run ftlc  rc=0 md5=4439a7a296ee out='1 1\n'
```

## Dedup

see dedup-search.txt

