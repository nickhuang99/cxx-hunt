// Algorithms library (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}, o(4); std::transform(v.begin(), v.end(), o.begin(), [](int x){ return x*2; });
  printf("%d %d\n", o[1], o[3]); return 0; }
