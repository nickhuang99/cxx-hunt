// filter_view::iterator (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/filter_view/iterator.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5,6}; auto fv = v | std::views::filter([](int x){ return x%2==0; });
  auto it = fv.begin(); int a = *it; ++it; int b = *it; printf("%d %d\n", a, b); return 0; }
