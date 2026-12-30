// std::ranges::is_heap (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/is_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{9, 5, 6}; std::vector<int> u{1, 2, 3};
  printf("%d %d %d\n", (int)std::ranges::is_heap(v), (int)std::ranges::is_heap(u),
         (int)std::ranges::is_heap(u, std::greater<>{})); return 0; }
