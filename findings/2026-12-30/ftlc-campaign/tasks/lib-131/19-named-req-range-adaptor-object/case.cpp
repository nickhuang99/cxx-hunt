#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3,1,2};
  auto r = std::views::reverse(v);
  auto t = std::views::transform(v, [](int x){ return x * 2; });
  std::printf("rev=%d t0=%d\n", *std::ranges::begin(r), *std::ranges::begin(t)); }
