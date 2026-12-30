// std::ranges::make_heap (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/make_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3, 1, 4, 1, 5};
  std::ranges::make_heap(v.begin(), v.end(), std::greater<>{});
  printf("%d %d\n", v[0], (int)std::ranges::is_heap(v.begin(), v.end(), std::greater<>{})); return 0; }
