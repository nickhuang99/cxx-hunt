# Issue draft — lib-107: std::weak_ptr::owner_hash

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::weak_ptr::owner_hash` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-107/09-memory-weak-ptr-owner-hash-v2/case.cpp:4:32: error: no member function named 'owner_hash' in 'std::weak_ptr<int>'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main(){ auto p1 = std::make_shared<int>(1); std::weak_ptr<int> w1 = p1, w2 = p1;
  std::printf("%d\n", (int)(w1.owner_hash() == w2.owner_hash())); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#140', '#141', '#279', '#302']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1621 — reference it, do not re-file.
