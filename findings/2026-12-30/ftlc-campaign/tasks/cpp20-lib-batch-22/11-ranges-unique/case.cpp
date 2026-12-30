// ranges::unique (C++20, [alg.unique] / P0896R4)
// why: range-taking unique returns a subrange [new_end, old_end) of the removed
//      tail, and accepts (comp, proj) in that order.
#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

struct S { int key; };

int main() {
  // 1) consecutive duplicates collapse
  std::vector<int> v{1, 1, 2, 2, 2, 3, 1};
  auto r1 = std::ranges::unique(v);
  std::printf("u size=%ld keep=%d,%d,%d,%d\n", (long)r1.size(), v[0], v[1], v[2], v[3]);

  // 2) custom predicate (equal mod 10)
  std::vector<int> w{11, 21, 2, 3, 13, 4};
  auto r2 = std::ranges::unique(w, [](int a, int b) { return a % 10 == b % 10; });
  std::printf("pred size=%ld keep=%d,%d,%d,%d\n", (long)r2.size(), w[0], w[1], w[2], w[3]);

  // 3) already unique -> empty subrange, input unchanged
  std::vector<int> n{1, 2, 3};
  auto r3 = std::ranges::unique(n);
  std::printf("nodup=%d,%d,%d size=%ld\n", n[0], n[1], n[2], (long)r3.size());

  // 4) projection: comp defaults to ranges::equal_to, proj is the 3rd parameter
  std::vector<S> s{{1}, {1}, {2}, {2}, {1}};
  auto r4 = std::ranges::unique(s, std::ranges::equal_to{}, &S::key);
  std::printf("proj size=%ld keep=%d,%d,%d\n", (long)r4.size(), s[0].key, s[1].key, s[2].key);

  // 5) iterator pair form
  std::vector<int> p{5, 5, 6};
  auto r5 = std::ranges::unique(p.begin(), p.end());
  std::printf("iter size=%ld keep=%d,%d\n", (long)r5.size(), p[0], p[1]);

  // 6) empty range
  std::vector<int> e;
  auto r6 = std::ranges::unique(e);
  std::printf("empty size=%ld\n", (long)r6.size());
  return 0;
}
