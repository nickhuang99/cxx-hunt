#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{10,20}; auto ev = std::views::enumerate(v);
  auto it = ev.begin();
  auto r = std::ranges::iter_move(it);
  std::printf("%d %d\n", (int)std::get<0>(r), std::get<1>(r)); }
