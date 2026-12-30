// C++ named requirement: RandomNumberEngine (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/RandomNumberEngine.html
#include <random>
#include <cstdio>
int main(){ std::mt19937 g; g.seed(7); unsigned a = g(); g.seed(7); unsigned b = g();
  printf("%d %d\n", (int)(a == b), (int)(std::mt19937::min() < std::mt19937::max())); return 0; }
