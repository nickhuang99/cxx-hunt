#include <functional>
#include <cstdio>
int main(){ std::ranges::greater gt;
  printf("%d %d\n", (int)gt(2, 1), (int)gt(1, 2)); }
