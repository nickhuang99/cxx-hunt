// take_view::sentinel operator== (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/take_view/sentinel/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto tv = std::views::take(v, 2);
  auto it = tv.begin(); auto se = tv.end(); int n=0; while (it != se) { ++it; ++n; }
  printf("%d %d\n", n, (int)(it == se)); return 0; }
