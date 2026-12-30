// take_view::sentinel (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/take_view/sentinel.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto tv = std::views::take(v, 3);
  auto it = tv.begin(); auto se = tv.end(); int n=0, s=0; while (it != se) { s += *it; ++it; ++n; }
  printf("%d %d\n", n, s); return 0; }
