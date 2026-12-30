#include <span>
#include <cstdio>
int main(){ int a[3] = {1,2,3};
  std::span<int> s(a);
  s.at(1) = 42;
  printf("%d\n", a[1]); }
