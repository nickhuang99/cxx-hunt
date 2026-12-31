# Issue draft — lib-109: std::text_encoding::operator==

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::text_encoding::operator==` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/07-text-text-encoding-operator-eq/case.cpp:3:22: error: use of undeclared identifier 'text_encoding'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <text_encoding>
#include <cstdio>
int main(){ auto a = std::text_encoding::literal(), b = std::text_encoding::literal();
  std::printf("%d\n", (int)(a == b)); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#1', '#6', '#17', '#32']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1339 — reference it, do not re-file.
