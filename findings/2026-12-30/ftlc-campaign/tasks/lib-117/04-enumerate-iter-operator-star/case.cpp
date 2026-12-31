#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{7,8}; auto ev = std::views::enumerate(v);
  auto t = *ev.begin();
  std::printf("%d %d\n", (int)std::get<0>(t), std::get<1>(t)); }
