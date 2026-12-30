// minimal repro for lib-023/15-feature-test: __cplusplus value under -std=c++20
// gcc 16.2.0 / clang 23.1.7 print 202002; ftlc 0.5.5 prints 202302 (known #1619)
#include <cstdio>
int main(){ std::printf("%ld\n", (long)__cplusplus); return 0; }
