// join_view::sentinel operator== (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/join_view/sentinel/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::vector<int>> vv{{1},{2}};
  auto jv = vv | std::views::join; auto it = jv.begin(); auto se = jv.end();
  int n=0; while (it != se) { ++it; ++n; } printf("%d %d\n", n, (int)(it == se)); return 0; }
