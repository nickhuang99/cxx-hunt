// ranges::sample (C++20, [alg.random.sample] / P0896R4)
// why: select N elements uniformly at random without replacement from a range,
//      writing them to an output iterator and returning it. The standard fixes
//      only the invariants (not exact seeded values), so this case checks them.
#include <algorithm>
#include <cstdio>
#include <random>
#include <vector>

int main() {
  std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

  // 1) n < N: exactly n distinct elements drawn from the population
  std::vector<int> o(4, -1);
  std::mt19937 g(42);
  auto i1 = std::ranges::sample(v, o.begin(), 4, g);
  int inrange = 0, distinct = 1;
  for (int x : o) if (x >= 0 && x < 10) ++inrange;
  for (size_t i = 0; i < o.size(); ++i)
    for (size_t j = i + 1; j < o.size(); ++j) if (o[i] == o[j]) distinct = 0;
  std::printf("n4 out=%ld inrange=%d distinct=%d\n", (long)(i1 - o.begin()), inrange, distinct);

  // 2) n == 0: output untouched, iterator at start
  std::vector<int> z(3, -1);
  std::mt19937 g2(42);
  auto i2 = std::ranges::sample(v, z.begin(), 0, g2);
  std::printf("n0=%d,%d,%d ret=%ld\n", z[0], z[1], z[2], (long)(i2 - z.begin()));

  // 3) n >= range size: all elements copied
  std::vector<int> all(10, -1);
  std::mt19937 g3(42);
  std::ranges::sample(v, all.begin(), 12, g3);
  std::vector<int> s = all;
  std::sort(s.begin(), s.end());
  std::printf("all=%d\n", (int)(s == v));

  // 4) empty population with n>0: nothing written
  std::vector<int> e, eo(2, -1);
  std::mt19937 g4(1);
  std::ranges::sample(e, eo.begin(), 2, g4);
  std::printf("empty=%d,%d\n", eo[0], eo[1]);

  // 5) iterator form with input ending sentinel (ranges::sample(I, S, O, n, g))
  std::vector<int> o5(2, -1);
  std::mt19937 g5(3);
  std::ranges::sample(v.begin(), v.end(), o5.begin(), 2, g5);
  std::printf("iter=%d\n", (int)(o5[0] >= 0 && o5[1] >= 0 && o5[0] != o5[1]));
  return 0;
}
