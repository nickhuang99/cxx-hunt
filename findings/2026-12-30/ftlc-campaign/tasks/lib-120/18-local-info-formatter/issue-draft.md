# Issue draft (candidate — HP must reproduce before filing)

**Title**: C++20: std::formatter<std::chrono::local_info> — std::formatter<std::chrono::local_info> has a deleted copy constructor (cannot format local_info)
**Version**: ftlc 0.5.9 (x64-linux official)  /  gcc 16.2.0  /  clang 22.1.8
**Flags**: -std=c++20 -O0 (FTLC_NOCACHE=1)

## Minimal repro (repro_min.cpp)

```cpp
#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_info li{}; li.result = std::chrono::local_info::unique;
  std::string s = std::format("{}", li);
  std::printf("%d\n", (int)!s.empty()); }
```

## Observed (result.txt)

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=1
run gcc   rc=0 md5=b026324c6904 out='1\n'
run clang rc=0 md5=b026324c6904 out='1\n'
ftlc  cc=1 err="/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-120/18-local-info-formatter/case.cpp:6:19: error: call to deleted copy constructor of 'std::formatter<std::chrono::local_info, char>'"
```

## Dedup

see dedup-search.txt

