#include <mdspan>
#include <cstdio>
int main(){ auto s = std::strided_slice(1, 4, 2);
  printf("%d %d %d\n", (int)s.offset, (int)s.extent, (int)s.stride); }
