#include <generator>
#include <cstdio>
std::generator<int> g(){ co_yield 3; }
int main(){ for (int x : g()) printf("%d\n", x); }
