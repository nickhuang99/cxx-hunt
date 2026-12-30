// map::swap (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/swap.html
#include <map>
#include <cstdio>
int main(){ std::map<int,int> a{{1,10}}, b{{2,20},{3,30}}; a.swap(b);
  printf("%zu %d %d\n", a.size(), a.begin()->first, a.begin()->second); return 0; }
