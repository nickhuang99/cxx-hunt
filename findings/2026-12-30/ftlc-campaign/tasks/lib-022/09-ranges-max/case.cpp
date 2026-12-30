// std::ranges::max (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/max.html
#include <algorithm>
#include <vector>
#include <cstdio>
#include <initializer_list>
struct P { int k; };
int main(){ std::vector<P> v{{2}, {8}, {5}};
  printf("%d %d %d\n", std::ranges::max(v, {}, &P::k).k,
         std::ranges::max({4, 9, 2}),
         std::ranges::max(3, 7)); return 0; }
