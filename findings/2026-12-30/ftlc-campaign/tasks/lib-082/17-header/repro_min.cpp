// minimal repro: __cplusplus value under -std=c++11
#include <cstdio>
int main(){ std::printf("%ld\n", (long)__cplusplus); return 0; }
