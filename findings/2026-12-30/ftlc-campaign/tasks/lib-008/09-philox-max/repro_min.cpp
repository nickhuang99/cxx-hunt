// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <random>
#include <cstdio>
int main(){ printf("%u\n", (unsigned)std::philox4x32::max()); }
