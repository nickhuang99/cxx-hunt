#include <algorithm>
#include <random>
#include <vector>
#include <cstdio>
int main(){ std::mt19937 g(7); std::vector<int> v(3);
  std::ranges::generate_random(v, g);
  printf("%d %d %d\n", v[0], v[1], v[2]); }
