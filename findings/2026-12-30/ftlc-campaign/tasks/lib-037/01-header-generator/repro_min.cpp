// minimal repro (same as case.cpp)
#include <generator>
#include <cstdio>
std::generator<int> gen(){ co_yield 1; co_yield 2; }
int main(){ int s = 0; for (int x : gen()) s += x; printf("%d\n", s); }
