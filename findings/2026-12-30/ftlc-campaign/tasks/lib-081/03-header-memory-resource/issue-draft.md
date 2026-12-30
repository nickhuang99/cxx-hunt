# issue-draft — KNOWN family #1371/#1373/#1413/#1414/#1415/#1615 — C++17/20/23 library facility usable under -std=c++11 (missing version gate)

status: KNOWN (no new issue)

feature: Standard library header <memory_resource>Â (C++17) (lib-081/03-header-memory-resource)

version: ftlc 0.5.5 (x64-linux), HEAD 04df8fc49ed8; flags -std=c++11 -O0

## repro_min.cpp
```cpp
// cppreference-listed C++17/20/23 header/type is usable under -std=c++11 (gcc/clang reject)
// (see sibling case.cpp of this slug; header/type = the page's facility)
```

## standard basis
ISO C++11 [any] — a C++17/20/23 facility is not declared in a C++11 translation unit; cppreference page marks 'since C++17/20/23'.

## dedup
q=repo:rysana-os/ftlc -std=c++11 header -> 10 hits; relevant:
  #1615 open C++11: ftlc accepts C++17 <filesystem> / std::filesystem under -std=c++11 (missing version gate)
  #1494 open C++11: unordered_set::contains (C++20) and unordered_*::extract/merge ...
  #1614 open C++11: ftlc accepts C++14 std::tuple_size_v ...
  #1244 open C++11: std::atomic<T> accepts non-trivially-copyable T
-> same root (missing __cplusplus gate in embedded library); known family, NOT re-filed.

## observed
| compiler | cc | run | md5 |
|---|---|---|---|
| gcc 16.2.0 | 1 | n/a | - |
| clang 23.1.7 | 1 | n/a | - |
| ftlc 0.5.5 | 0 | 0 | ba9ab89d51bd |
