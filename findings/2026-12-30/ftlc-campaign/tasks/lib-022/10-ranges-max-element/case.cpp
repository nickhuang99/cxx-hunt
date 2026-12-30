// std::ranges::max_element (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/max_element.html
#include <algorithm>
#include <vector>
#include <cstdio>
struct P { int k; };
int main(){ std::vector<P> v{{2}, {8}, {5}};
  auto it = std::ranges::max_element(v, {}, &P::k);
  printf("%ld %d\n", (long)(it - v.begin()), it->k); return 0; }
