// std::ranges::min (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/min.html
#include <algorithm>
#include <vector>
#include <cstdio>
struct P { int k; };
int main(){ std::vector<P> v{{2}, {8}, {5}};
  printf("%d %d %d\n", std::ranges::min(v, {}, &P::k).k,
         std::ranges::min({4, 9, 2}),
         std::ranges::min(3, 7)); return 0; }
