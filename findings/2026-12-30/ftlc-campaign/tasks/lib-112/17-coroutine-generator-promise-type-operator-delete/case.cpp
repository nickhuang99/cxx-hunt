#include <generator>
#include <cstdio>
std::generator<int> g(){ co_yield 1; }
int main(){ auto s = g(); std::printf("%d\n", *s.begin()); }
