// ranges::partition (C++20, [alg.partitions] / P0896R4)
// why: range-taking partition with projection; returns a subrange [partition_point,
//      end) — the elements for which the predicate was false.
#include <algorithm>
#include <cstdio>
#include <vector>

struct S { int k; };

int main() {
  // 1) partition evens first
  std::vector<int> v{1, 2, 3, 4, 5, 6};
  auto r1 = std::ranges::partition(v, [](int x) { return x % 2 == 0; });
  int evens = 0;
  for (int x : v) if (x % 2 == 0) ++evens;
  std::printf("part size=%ld evens=%d first_two=%d,%d\n", (long)r1.size(), evens, v[0], v[1]);

  // 2) all-true predicate: result subrange empty
  std::vector<int> a{1, 2, 3};
  auto r2 = std::ranges::partition(a, [](int x) { return true; });
  std::printf("all=true size=%ld\n", (long)r2.size());

  // 3) all-false predicate: result is the whole range
  auto r3 = std::ranges::partition(a, [](int x) { return false; });
  std::printf("all=false size=%ld\n", (long)r3.size());

  // 4) projection
  std::vector<S> s{{1}, {2}, {3}, {4}};
  auto r4 = std::ranges::partition(s, [](int k) { return k % 2 == 0; }, &S::k);
  std::printf("proj size=%ld first=%d second=%d\n", (long)r4.size(), s[0].k, s[1].k);

  // 5) empty range
  std::vector<int> e;
  auto r5 = std::ranges::partition(e, [](int x) { return x > 0; });
  std::printf("empty size=%ld\n", (long)r5.size());
  return 0;
}
