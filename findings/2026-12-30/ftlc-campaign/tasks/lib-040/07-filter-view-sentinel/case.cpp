// filter_view::sentinel (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/filter_view/sentinel.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto fv = v | std::views::filter([](int x){ return x%2==1; });
  auto it = fv.begin(); auto se = fv.end(); int n=0; while (it != se) { ++it; ++n; }
  printf("%d %d\n", n, (int)(it == se)); return 0; }
