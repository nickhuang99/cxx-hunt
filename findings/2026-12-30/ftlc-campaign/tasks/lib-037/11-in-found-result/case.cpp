#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{1,2,3};
  auto r = std::ranges::next_permutation(a);
  printf("%d %d\n", (int)r.found, (int)std::is_same_v<std::ranges::in_found_result<decltype(a.begin())>, decltype(r)>); }
