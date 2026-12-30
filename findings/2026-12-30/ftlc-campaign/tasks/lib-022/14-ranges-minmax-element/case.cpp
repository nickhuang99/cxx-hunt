// std::ranges::minmax_element (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/minmax_element.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{5, 1, 9, 3};
  auto r = std::ranges::minmax_element(v);
  printf("%ld %d %ld %d\n", (long)(r.min - v.begin()), *r.min, (long)(r.max - v.begin()), *r.max); return 0; }
