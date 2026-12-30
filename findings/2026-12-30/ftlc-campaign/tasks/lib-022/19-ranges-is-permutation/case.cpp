// std::ranges::is_permutation (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/is_permutation.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1, 2, 3}, b{3, 1, 2}, c{1, 2, 4};
  printf("%d %d %d\n", (int)std::ranges::is_permutation(a, b),
         (int)std::ranges::is_permutation(a, c),
         (int)std::ranges::is_permutation(a.begin(), a.end(), b.begin(), b.end())); return 0; }
