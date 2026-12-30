// stride_view::iterator iter_move (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/stride_view/iterator/iter_move.html
#include <ranges>
#include <vector>
#include <type_traits>
#include <cstdio>
int main(){ std::vector<int> v{5,6,7,8}; auto sv = std::views::stride(v, 2);
  auto it = sv.begin();
  auto&& r = std::ranges::iter_move(it);
  printf("%d %d\n", (int)std::is_same_v<decltype(r), int&&>, (int)r);
  return 0; }
