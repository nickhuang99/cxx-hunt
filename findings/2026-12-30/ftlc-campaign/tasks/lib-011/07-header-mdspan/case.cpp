#include <mdspan>
#include <cstdio>
int main(){ int a[6]; std::mdspan<int, std::extents<int,2,3>> m(a, 2, 3);
  m(1,2) = 5; printf("%d %zu\n", m(1,2), m.rank()); }
