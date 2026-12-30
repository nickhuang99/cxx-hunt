#include <functional>
#include <cstdio>
struct F { int v; int operator()(int x) const { return x + v; } };
int main(){ F f{10}; auto r = std::ref(f);
  printf("%d\n", r(5)); }
