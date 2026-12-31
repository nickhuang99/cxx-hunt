#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{10,20,30}; auto ev = std::views::enumerate(v);
  std::printf("%d %d\n", (int)std::get<0>(ev.begin()[2]), std::get<1>(ev.begin()[1])); }
