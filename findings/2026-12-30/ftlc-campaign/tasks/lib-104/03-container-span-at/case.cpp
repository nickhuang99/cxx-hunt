#include <span>
#include <cstdio>
int main(){ int a[3] = {10,20,30};
  const std::span<int> s(a);
  printf("%d %d\n", s.at(0), s.at(2)); }
