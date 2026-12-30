// unordered_multimap::operator== (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_multimap/operator_cmp.html
#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> a{{1,2},{1,3}}, b{{1,3},{1,2}}, c{{1,2}};
  printf("%d %d\n", (int)(a==b), (int)(a==c)); return 0; }
