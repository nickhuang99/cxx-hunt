#include <random>
#include <cstdio>
int main(){ std::philox_engine e(42); std::printf("%u\n", e()); }
