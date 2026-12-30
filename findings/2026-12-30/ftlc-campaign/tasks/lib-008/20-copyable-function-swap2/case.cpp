#include <functional>
#include <cstdio>
int main(){ std::copyable_function<int()> a = []{ return 1; }, b = []{ return 2; };
  std::swap(a, b);
  printf("%d %d\n", a(), b()); }
