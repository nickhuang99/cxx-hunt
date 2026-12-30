// std::ranges::lexicographical_compare (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/lexicographical_compare.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1, 2, 3}, b{1, 2, 4}, c{1, 2, 3, 0};
  printf("%d %d %d %d\n", (int)std::ranges::lexicographical_compare(a, b),
         (int)std::ranges::lexicographical_compare(b, a),
         (int)std::ranges::lexicographical_compare(a, c),
         (int)std::ranges::lexicographical_compare(a, a)); return 0; }
