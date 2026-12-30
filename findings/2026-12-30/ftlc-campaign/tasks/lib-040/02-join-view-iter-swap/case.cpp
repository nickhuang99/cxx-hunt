// ranges::iter_swap(join_view::iterator) (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/join_view/iterator/iter_swap.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::vector<int>> vv{{1,2},{3,4}};
  auto jv = vv | std::views::join; auto a = jv.begin(); auto b = jv.begin(); ++b;
  std::ranges::iter_swap(a, b); printf("%d %d\n", vv[0][0], vv[0][1]); return 0; }
