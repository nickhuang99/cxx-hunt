// ranges::iter_move(transform_view::iterator) (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/transform_view/iterator/iter_move.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{5,6,7}; auto tv = v | std::views::transform([](int x){ return x+1; });
  auto it = tv.begin(); int a = std::ranges::iter_move(it); ++it; int b = std::ranges::iter_move(it);
  printf("%d %d\n", a, b); return 0; }
