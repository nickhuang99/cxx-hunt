# Issue draft — lib-106: std::is_sufficiently_aligned

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::is_sufficiently_aligned` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-106/17-memory-is-sufficiently-aligned/case.cpp:3:65: error: use of undeclared identifier 'is_sufficiently_aligned'

## Minimal repro (`repro_min.cpp`)
```cpp
#include <memory>
#include <cstdio>
int main(){ alignas(16) char c[16]; std::printf("%d %d\n", (int)std::is_sufficiently_aligned<8>(c), (int)std::is_sufficiently_aligned<32>(c)); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#10', '#81', '#222', '#40', '#110']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1357 — reference it, do not re-file.
