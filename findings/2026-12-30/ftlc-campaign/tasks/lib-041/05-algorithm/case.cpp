// Algorithms library (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3,1,2,5,4}; std::sort(v.begin(), v.end());
  auto it = std::find(v.begin(), v.end(), 5); int c = (int)std::count(v.begin(), v.end(), 2);
  printf("%d %d %d\n", *it, c, v[0]); return 0; }
