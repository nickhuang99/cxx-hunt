// elements_view::sentinel comparison (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/elements_view/sentinel/operator_cmp.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[3] = {{1,'a'},{2,'b'},{3,'c'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin(); auto se = ev.end();
  int n=0; while (!(it == se)) { ++it; ++n; } printf("%d %d\n", n, (int)(it == se)); return 0; }
