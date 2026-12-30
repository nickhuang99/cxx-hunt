// unordered_multimap::swap (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/swap.html
#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> a{{1,2}}, b{{3,4},{5,6}}; a.swap(b);
  printf("%zu %zu %zu %zu\n", a.size(), b.size(), a.count(3), a.count(1)); return 0; }
