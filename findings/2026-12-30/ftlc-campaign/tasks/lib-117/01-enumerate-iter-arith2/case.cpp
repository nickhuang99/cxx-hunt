#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{10,20,30,40}; auto ev = std::views::enumerate(v);
  auto it = ev.begin();
  auto it2 = it + 2;
  std::printf("%d %d %ld\n", (int)std::get<0>(*it2), std::get<1>(*it2), (long)(it2 - it)); }
