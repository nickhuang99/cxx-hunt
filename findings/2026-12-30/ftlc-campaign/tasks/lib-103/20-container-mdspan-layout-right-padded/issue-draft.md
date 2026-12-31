# Issue draft — lib-103: std::layout_right_padded

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::layout_right_padded` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-103/20-container-mdspan-layout-right-padded/case.cpp:3:28: error: 'std::layout_right_padded' does not name a type

## Minimal repro (`repro_min.cpp`)
```cpp
#include <mdspan>
#include <cstdio>
int main(){ using M = std::layout_right_padded<2>::mapping<std::dextents<int,2>>;
  M m(std::dextents<int,2>{3,4}, 4);
  printf("%d %d\n", (int)m.stride(0), (int)m(1,2)); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#1', '#10', '#791', '#808', '#1233']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1350 — reference it, do not re-file.
