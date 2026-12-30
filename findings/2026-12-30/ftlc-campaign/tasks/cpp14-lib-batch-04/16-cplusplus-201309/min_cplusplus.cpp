// min repro: under -std=c++14 __cplusplus must be 201402L
#include <cstdio>
int main() { std::printf("__cplusplus=%ld\n", (long)__cplusplus); return 0; }
