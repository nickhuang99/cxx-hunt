// std::for_each (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/for_each.html
#include <algorithm>
#include <vector>
#include <cstdio>
struct Count { int n = 0; void operator()(int){ ++n; } };
int main(){ std::vector<int> v{1,2,3};
  Count c = std::for_each(v.begin(), v.end(), Count{});
  printf("%d %d\n", c.n, v[2]); return 0; }
