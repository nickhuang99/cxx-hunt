// join_view::iterator operator== (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/join_view/iterator/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::vector<int>> vv{{1,2},{3},{4,5}};
  auto jv = vv | std::views::join; auto a = jv.begin(), b = jv.begin(), e = jv.end();
  ++b; printf("%d %d %d\n", (int)(a==b), (int)(a==e), (int)(a==jv.begin())); return 0; }
