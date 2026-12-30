// std::ranges::minmax (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/minmax.html
#include <algorithm>
#include <cstdio>
int main(){ auto r = std::ranges::minmax({4, 9, 2});
  auto s = std::ranges::minmax(3, 7);
  printf("%d %d %d %d\n", r.min, r.max, s.min, s.max); return 0; }
