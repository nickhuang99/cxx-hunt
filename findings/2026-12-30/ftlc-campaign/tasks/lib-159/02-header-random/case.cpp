#include <random>
#include <cstdio>
int main(){ std::mt19937 g(1); std::uniform_int_distribution<int> d(1,1); std::printf("%d\n", d(g)); }
