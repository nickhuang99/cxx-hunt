#include <generator>
#include <cstdio>
std::generator<int> g(){ co_yield 2; }
int main(){ auto s = g(); std::printf("%d\n", *s.begin()); }
