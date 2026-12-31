# Issue draft — lib-104: std::submdspan_mapping_result

## Summary
ftlc 0.5.9 disagrees with gcc 16.2.0 / clang 23.1.7 on `std::submdspan_mapping_result` under `-std=c++26 -O0`.

## Measured (2026-12-31, ftlc 0.5.9 x64-linux, gcc 16.2.0, clang 23.1.7 + libstdc++16.2.0 headers)
- gcc  cc=0
- clang cc=0
- ftlc cc=1
- note: gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-104/02-container-mdspan-submdspan-mapping-result/case.cpp:3:28: error: 'std::submdspan_mapping_result' does not name a type

## Minimal repro (`repro_min.cpp`)
```cpp
#include <mdspan>
#include <cstdio>
int main(){ using R = std::submdspan_mapping_result<std::layout_right::mapping<std::extents<int,2,3>>>;
  R r{};
  std::printf("%zu\n", sizeof(r.offset)); }
```

## Dedup
see `dedup-search.txt`; local hits: ['#791', '#10', '#1', '#9', '#230']

## Expected
ftlc should match gcc/clang behaviour for this member in `-std=c++26`.

## Known family
Matches existing issue #1624 — reference it, do not re-file.
