# Issue draft — lib-109: std::hash<std::text_encoding>

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::hash<std::text_encoding>` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/06-text-text-encoding-hash/case.cpp:4:13: error: use of undeclared identifier 'text_encoding'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <text_encoding>
#include <functional>
#include <cstdio>
int main(){ std::text_encoding e = std::text_encoding::literal(); std::hash<std::text_encoding> h;
  std::printf("%d\n", (int)(h(e) == h(e))); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#204', '#279', '#321', '#328']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1339 — reference it, do not re-file.
