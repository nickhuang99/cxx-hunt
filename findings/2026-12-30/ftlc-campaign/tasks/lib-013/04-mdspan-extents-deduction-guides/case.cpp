#include <mdspan>
#include <cstdio>
int main(){ std::extents e(2, 3);
  printf("%zu %d\n", e.rank(), (int)e.extent(1)); }
