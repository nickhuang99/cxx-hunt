// ranges::is_partitioned (C++20, [alg.partitions] / P0896R4)
// why: range-taking is_partitioned with projection; returns bool.
#include <algorithm>
#include <cstdio>
#include <vector>

struct S { int k; };

int main() {
  // 1) partitioned: evens before odds
  std::vector<int> v{2, 4, 6, 1, 3};
  bool b1 = std::ranges::is_partitioned(v, [](int x) { return x % 2 == 0; });
  std::printf("part=%d\n", (int)b1);

  // 2) not partitioned
  std::vector<int> w{2, 1, 4};
  bool b2 = std::ranges::is_partitioned(w, [](int x) { return x % 2 == 0; });
  std::printf("nopart=%d\n", (int)b2);

  // 3) empty range is trivially partitioned
  std::vector<int> e;
  bool b3 = std::ranges::is_partitioned(e, [](int x) { return x > 0; });
  std::printf("empty=%d\n", (int)b3);

  // 4) all match / none match
  std::vector<int> a{1, 2, 3};
  std::printf("all=%d none=%d\n",
              (int)std::ranges::is_partitioned(a, [](int x) { return true; }),
              (int)std::ranges::is_partitioned(a, [](int x) { return false; }));

  // 5) projection
  std::vector<S> s{{2}, {4}, {1}};
  std::printf("proj=%d\n",
              (int)std::ranges::is_partitioned(s, [](int k) { return k % 2 == 0; }, &S::k));
  return 0;
}
