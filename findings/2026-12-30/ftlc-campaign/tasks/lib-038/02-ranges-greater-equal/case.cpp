#include <functional>
#include <cstdio>
int main(){ std::ranges::greater_equal ge;
  printf("%d %d %d\n", (int)ge(2, 1), (int)ge(1, 1), (int)ge(1, 2)); }
