// std::ranges::sort (C++17 feature-list entry; the real feature is C++20 P0896R4)
// why: ranges::sort sorts a whole range object directly (projection + comparator, constrained).
// NOTE: under -std=c++17 this header/symbol does not exist in a conforming library
//       (gcc 16.2 / clang 23.1.7 with libstdc++-11 both reject <ranges>/std::ranges).
#include <algorithm>
#include <vector>
#include <ranges>
#include <cstdio>
int main(){
  std::vector<int> v{3,1,2};
  std::ranges::sort(v);
  std::printf("%d,%d,%d\n", v[0], v[1], v[2]);
  return 0;
}
