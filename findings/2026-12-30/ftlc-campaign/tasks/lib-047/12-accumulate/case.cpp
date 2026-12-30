// std::accumulate (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/accumulate.html
#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4};
  printf("%d %d\n", std::accumulate(v.begin(), v.end(), 0), std::accumulate(v.begin(), v.end(), 1, [](int a, int b){ return a*b; })); return 0; }
