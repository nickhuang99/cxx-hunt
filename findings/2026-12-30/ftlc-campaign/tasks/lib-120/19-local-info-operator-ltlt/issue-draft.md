# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++20: std::chrono::operator<<(local_info) — chrono::operator<<(local_info) is missing (rejects-valid)
**Version**: ftlc 0.5.9 (x64-linux official)  /  gcc 16.2.0  /  clang 22.1.8
**Flags**: -std=c++20 -O0 (FTLC_NOCACHE=1)

## Minimal repro (repro_min.cpp)

```cpp
#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_info li{}; li.result = std::chrono::local_info::unique;
  std::ostringstream o; o << li; std::printf("%s\n", o.str().c_str()); }
```

## Observed (result.txt)

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=e6405bef635b out='[[1970-01-01 00:00:00,1970-01-01 00:00:00,00:00:00,0min,]]\n'
run clang rc=0 md5=e6405bef635b out='[[1970-01-01 00:00:00,1970-01-01 00:00:00,00:00:00,0min,]]\n'
ftlc  cc=1 err="/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-120/19-local-info-operator-ltlt/case.cpp:6:27: error: invalid operands 'std::ostringstream' and 'std::chrono::local_info' to binary 'opera"
```

## Dedup

see dedup-search.txt

