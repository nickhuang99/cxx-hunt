// Numerics library (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric.html
#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; int g = std::gcd(12, 18); int l = std::lcm(4, 6);
  printf("%d %d %d\n", g, l, std::accumulate(v.begin(), v.end(), 0)); return 0; }
