#include <ranges>
#include <cstdio>
int main(){ int a[5] = {10,20,30,40,50}; std::ranges::subrange r(a, a + 3);
  auto it = get<0>(r); auto se = get<1>(r);
  printf("%d %td\n", *it, se - it); }
