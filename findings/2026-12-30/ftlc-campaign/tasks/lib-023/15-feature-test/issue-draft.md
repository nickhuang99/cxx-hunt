# issue-draft — lib-023/15-feature-test: __cplusplus is 202302L under -std=c++20

status: **NOT a new issue** — known #1619 (`__cplusplus = 202302 under -std=c++11/14/17/20`, filed from lib-081/02-header).

feature: feature_test page (lib-023/15-feature-test), cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html`
version: ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8); flags -std=c++20 -O0

## repro_min.cpp
```cpp
// minimal repro: __cplusplus value under -std=c++20
#include <cstdio>
int main(){ std::printf("%ld\n", (long)__cplusplus); return 0; }
```
(also stored in repro_min.cpp alongside case.cpp)

## observed (result.txt)
- gcc 16.2.0: __cplusplus=202002L (cc=0, rc=0)
- clang 23.1.7: __cplusplus=202002L (cc=0, rc=0)
- ftlc 0.5.5: __cplusplus=202302L (cc=0, rc=0) -> DIFF

All other parts of case.cpp are identical across the three compilers:
__has_include(<version>) = 1; __has_cpp_attribute(nodiscard)=201907, maybe_unused=201603,
likely=201803, deprecated=201309, no_unique_address=201803, fallthrough=201603;
__cpp_inline_variables / __cpp_char8_t / __cpp_impl_coroutine / __cpp_consteval all defined.

## standard basis
ISO C++20 [cpp.predefined]/1: __cplusplus is set to 202002L when compiling C++20.
ftlc documents (docs/differences.md:33-35) that every -std= below c++26 compiles as C++23;
that makes __cplusplus=202302L a documented deviation but still a value mismatch against
cppreference's C++20 feature-test page (the page states __cplusplus for C++20 = 202002L).

## dedup
dedup-search.txt: local snapshot 1274 issues -> #1619 (same root cause, filed from
lib-081/02-header) and #701 (FTM value family). No new issue.
