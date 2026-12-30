// filter_view::iterator base() (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/filter_view/iterator.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto fv = v | std::views::filter([](int x){ return x%2==0; });
  auto it = fv.begin(); auto b = it.base();
  printf("%d %d\n", (int)(b - v.begin()), *it); return 0; }
