#include <utility>
#include <cstdio>
int main(){ int a = 1, b = 2;
  std::swap(a, b);
  int old = std::exchange(a, 9);
  printf("%d %d %d\n", b, old, a); }
