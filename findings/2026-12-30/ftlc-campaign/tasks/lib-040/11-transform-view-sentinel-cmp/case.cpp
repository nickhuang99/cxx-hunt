// transform_view::sentinel operator== (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/transform_view/sentinel/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; auto tv = v | std::views::transform([](int x){ return x*x; });
  auto it = tv.begin(); auto se = tv.end(); int n=0; while (it != se) { ++it; ++n; }
  printf("%d %d\n", n, (int)(it == se)); return 0; }
