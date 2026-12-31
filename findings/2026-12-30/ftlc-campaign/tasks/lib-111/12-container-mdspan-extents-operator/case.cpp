#include <mdspan>
#include <cstdio>
int main(){ std::extents<int,2,3> a{}; std::extents<int,2,3> b{};
  printf("%d\n", (int)(a == b)); }
