#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ int a[3] = {1,2,3}; using R = std::ranges::subrange<int*>;
  R r(a, a + 3);
  printf("%zu %d\n", std::tuple_size<R>::value, (int)std::tuple_size_v<R>); }
