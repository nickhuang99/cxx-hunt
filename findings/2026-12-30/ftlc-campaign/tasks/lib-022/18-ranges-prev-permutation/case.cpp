// std::ranges::prev_permutation (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/prev_permutation.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1, 3, 2};
  auto r = std::ranges::prev_permutation(v);
  printf("%d %d %d %d\n", (int)r.found, v[0], v[1], v[2]);
  std::vector<int> w{1, 2, 3};
  auto r2 = std::ranges::prev_permutation(w);
  printf("%d %d %d %d\n", (int)r2.found, w[0], w[1], w[2]); return 0; }
