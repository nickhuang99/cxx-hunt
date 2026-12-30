// std::ranges::pop_heap (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/pop_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{6, 5, 4, 1};
  std::ranges::make_heap(v.begin(), v.end());
  std::ranges::pop_heap(v.begin(), v.end());
  printf("%d %d %d\n", v.back(), v[0], (int)std::ranges::is_heap(v.begin(), v.end() - 1)); return 0; }
