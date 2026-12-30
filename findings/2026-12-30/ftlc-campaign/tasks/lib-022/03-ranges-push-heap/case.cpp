// std::ranges::push_heap (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/push_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1, 5, 6, 9, 4};
  std::ranges::push_heap(v.begin(), v.end() - 1);   // 先使前4个成堆
  std::ranges::push_heap(v.begin(), v.end());
  printf("%d %d\n", v[0], (int)std::ranges::is_heap(v.begin(), v.end())); return 0; }
