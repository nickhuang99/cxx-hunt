// C++ named requirement: RandomNumberDistribution (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/RandomNumberDistribution.html
#include <random>
#include <cstdio>
int main(){ std::uniform_int_distribution<int> d(1, 6); std::mt19937 g(1); int x = d(g);
  printf("%d %d\n", (int)(x >= 1 && x <= 6), (int)(d.min() == 1 && d.max() == 6)); return 0; }
