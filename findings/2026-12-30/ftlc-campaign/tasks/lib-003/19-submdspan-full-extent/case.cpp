#include <mdspan>
#include <cstdio>
int main(){ int a[12];
  std::mdspan<int, std::extents<int,3,4>> m(a, 3, 4);
  for (int i = 0; i < 12; ++i) a[i] = i;
  auto sub = std::submdspan(m, 1, std::full_extent);
  printf("%d %d\n", (int)sub.extent(0), (int)sub.rank()); }
