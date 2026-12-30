#include <generator>
#include <cstdio>
int main(){ auto g = []() -> std::generator<int> { co_yield 10; co_yield 20; };
  int s = 0; for (int x : g()) s += x; printf("%d\n", s); }
