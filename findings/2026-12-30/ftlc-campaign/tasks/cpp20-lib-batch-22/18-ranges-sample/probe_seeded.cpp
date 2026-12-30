// probe_seeded: exact seeded sample output for a fixed mt19937 seed.
// Standard leaves the draw sequence implementation-defined (cppreference
// "Possible implementation: selection sampling or reservoir sampling"), so an
// exact-value difference vs gcc/clang is not a defect unless undocumented.
#include <algorithm>
#include <cstdio>
#include <random>
#include <vector>
int main() {
  std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  std::vector<int> o(4, -1);
  std::mt19937 g(42);
  std::ranges::sample(v, o.begin(), 4, g);
  for (int x : o) std::printf("%d ", x);
  std::printf("\n");
  return 0;
}
