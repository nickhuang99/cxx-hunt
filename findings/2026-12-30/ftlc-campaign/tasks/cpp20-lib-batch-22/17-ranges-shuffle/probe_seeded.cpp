// probe_seeded: exact seeded permutation for a fixed engine seed.
// Standard leaves the engine->permutation mapping implementation-defined, so an
// exact-value difference vs gcc/clang is NOT a defect unless undocumented.
#include <algorithm>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>
int main() {
  std::vector<int> v(8);
  std::iota(v.begin(), v.end(), 1);
  std::mt19937 g(42);
  std::ranges::shuffle(v, g);
  for (int x : v) std::printf("%d ", x);
  std::printf("\n");
  return 0;
}
