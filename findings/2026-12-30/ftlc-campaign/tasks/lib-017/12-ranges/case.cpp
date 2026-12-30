// std::ranges (C++23) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges.html
#include <ranges>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cstdio>
int main(){ std::vector<int> v(6); std::ranges::iota(v, 1); std::ranges::reverse(v);
  std::ranges::sort(v);
  auto ev = v | std::views::filter([](int x){ return x % 2 == 0; });
  int sum = 0; for (int x : ev) sum += x;
  printf("%d %d %d %zu\n", v.front(), v.back(), sum, (size_t)std::ranges::count(v, 3)); return 0; }
