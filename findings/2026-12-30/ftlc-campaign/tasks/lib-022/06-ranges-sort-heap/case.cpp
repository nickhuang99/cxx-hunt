// std::ranges::sort_heap (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/sort_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3, 1, 4, 1, 5};
  std::ranges::make_heap(v.begin(), v.end());
  std::ranges::sort_heap(v.begin(), v.end());
  printf("%d %d %d %d %d\n", v[0], v[1], v[2], v[3], v[4]); return 0; }
