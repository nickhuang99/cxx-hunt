#include <span>
#include <cstdio>
int main(){ int a[3] = {4,5,6};
  std::span<int> s(a);
  s.back() = 9;
  printf("%d %d\n", s.back(), s.front()); }
