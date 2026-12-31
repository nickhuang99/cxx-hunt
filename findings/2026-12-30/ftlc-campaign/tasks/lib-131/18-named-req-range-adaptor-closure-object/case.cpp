#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4};
  auto c = std::views::filter([](int x){ return x % 2 == 0; });
  auto r = v | c;
  std::printf("n=%zu first=%d\n", (size_t)std::ranges::distance(r), *std::ranges::begin(r)); }
