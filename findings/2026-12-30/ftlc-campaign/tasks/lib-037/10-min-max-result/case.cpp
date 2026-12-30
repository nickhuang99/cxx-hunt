#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{3,1,2};
  auto r = std::ranges::minmax_element(a);
  printf("%d %d %d\n", *r.min, *r.max, (int)std::is_same_v<std::ranges::min_max_result<int*>, decltype(r)>); }
