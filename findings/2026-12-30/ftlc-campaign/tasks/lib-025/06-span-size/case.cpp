#include <span>
#include <cstdio>
int main(){ int a[4] = {1,2,3,4}; std::span<int> s(a);
  std::span<int, 3> f(a, 3);
  printf("%zu %zu %d\n", s.size(), f.size(), (int)s.empty()); }
