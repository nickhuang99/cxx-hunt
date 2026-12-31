#include <random>
#include <cstdio>
int main(){ std::philox_engine a(1), b(1); std::printf("%d\n", (int)(a == b)); }
