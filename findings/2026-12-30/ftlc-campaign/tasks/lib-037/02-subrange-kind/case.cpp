#include <ranges>
#include <cstdio>
int main(){
  int a[3] = {1,2,3};
  std::ranges::subrange<int*, int*, std::ranges::subrange_kind::sized> s1(a, a+3, 3);
  std::ranges::subrange<int*> s2(a, a+3);
  printf("%d %d %ld\n", (int)(std::ranges::subrange_kind::sized != std::ranges::subrange_kind::unsized),
    (int)(s1.size() == 3), (long)s2.size()); }
