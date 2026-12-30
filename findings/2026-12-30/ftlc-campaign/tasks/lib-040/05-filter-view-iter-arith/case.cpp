// filter_view::iterator operations (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/filter_view/iterator.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5,6}; auto fv = v | std::views::filter([](int x){ return x>3; });
  int sum=0; for (auto it = std::ranges::begin(fv); it != std::ranges::end(fv); ++it) sum += *it;
  printf("%d\n", sum); return 0; }
