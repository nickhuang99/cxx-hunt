#include <algorithm>
#include <random>
#include <vector>
#include <cstdio>
int main(){ std::mt19937 gen(42); std::vector<int> v(4);
  std::ranges::generate_random(v, gen);
  printf("%d %d\n", v[0], v[3]); }
