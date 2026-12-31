# Issue draft — lib-106: std::owner_equal

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::owner_equal` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-106/18-memory-owner-equal/case.cpp:3:58: error: use of undeclared identifier 'owner_equal'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main(){ auto p1 = std::make_shared<int>(1), p2 = p1; std::owner_equal eq;
  std::printf("%d %d\n", (int)eq(p1, p2), (int)eq(p1, std::make_shared<int>(1))); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#141', '#302', '#48', '#81']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1621 — reference it, do not re-file.
