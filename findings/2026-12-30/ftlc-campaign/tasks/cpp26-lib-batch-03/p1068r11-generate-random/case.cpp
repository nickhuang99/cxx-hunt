#include <algorithm>
#include <random>
#include <vector>
#include <cstdio>
// P1068R11: std::ranges::generate_random
int main() {
  std::mt19937 g(42);
  std::vector<int> v(5);
  std::ranges::generate_random(v, g);
  for (int x : v) printf("%d ", x);
  printf("\n");
  return 0;
}
