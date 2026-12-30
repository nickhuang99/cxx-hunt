#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{1,2,3}, b{4,5,6};
  swap(a, b);
  printf("%d %d %zu\n", a[0], b[0], a.size()); }
