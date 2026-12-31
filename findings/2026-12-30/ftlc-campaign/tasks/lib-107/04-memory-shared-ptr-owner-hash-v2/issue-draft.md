# Issue draft — lib-107: std::shared_ptr::owner_hash

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::shared_ptr::owner_hash` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-107/04-memory-shared-ptr-owner-hash-v2/case.cpp:4:32: error: no member function named 'owner_hash' in 'std::shared_ptr<int>'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main(){ auto p1 = std::make_shared<int>(1), p2 = p1;
  std::printf("%d\n", (int)(p1.owner_hash() == p2.owner_hash())); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#141', '#302', '#1163', '#10', '#238']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1621 — reference it, do not re-file.
