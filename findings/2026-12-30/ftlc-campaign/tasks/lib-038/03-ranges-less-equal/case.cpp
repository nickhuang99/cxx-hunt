#include <functional>
#include <cstdio>
int main(){ std::ranges::less_equal le;
  printf("%d %d %d\n", (int)le(1, 2), (int)le(2, 2), (int)le(2, 1)); }
