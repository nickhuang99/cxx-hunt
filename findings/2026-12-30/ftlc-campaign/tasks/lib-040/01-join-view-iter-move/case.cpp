// ranges::iter_move(join_view::iterator) (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/join_view/iterator/iter_move.html
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){ std::vector<std::vector<int>> vv{{1,2},{3}};
  auto jv = vv | std::views::join; auto it = jv.begin();
  int a = std::ranges::iter_move(it); ++it; int b = std::ranges::iter_move(it);
  printf("%d %d\n", a, b); return 0; }
