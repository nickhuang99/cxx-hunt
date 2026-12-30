// std::ranges::is_heap_until (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/is_heap_until.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{9, 5, 6, 7, 1};
  auto it = std::ranges::is_heap_until(v);
  printf("%ld\n", (long)(it - v.begin()));
  std::vector<int> w{9, 5, 6};
  printf("%ld\n", (long)(std::ranges::is_heap_until(w) - w.begin())); return 0; }
