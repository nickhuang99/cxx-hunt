// Algorithms library (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,2,3,4}; v.erase(std::unique(v.begin(), v.end()), v.end());
  printf("%zu %d\n", v.size(), v[2]); return 0; }
