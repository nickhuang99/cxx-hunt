// ranges::remove / ranges::remove_if (C++20, [alg.remove] / P0896R4)
// why: range overloads return a subrange [new_end, old_end) so the caller knows
//      which tail elements are "removed" without calling erase().
#include <algorithm>
#include <cstdio>
#include <vector>

struct S { int key; };

int main() {
  // 1) remove all 3s
  std::vector<int> v{1, 3, 2, 3, 4};
  auto r1 = std::ranges::remove(v, 3);
  std::printf("rem size=%ld keep=%d,%d,%d tail=%d,%d\n", (long)r1.size(),
              v[0], v[1], v[2], v[3], v[4]);

  // 2) remove_if with predicate, order preserved
  std::vector<int> w{1, 2, 3, 4, 5, 6};
  auto r2 = std::ranges::remove_if(w, [](int x) { return x % 2 == 0; });
  std::printf("rem_if size=%ld keep=%d,%d,%d\n", (long)r2.size(), w[0], w[1], w[2]);

  // 3) none removed -> empty subrange at end
  std::vector<int> n{1, 2};
  auto r3 = std::ranges::remove(n, 9);
  std::printf("none=%d,%d size=%ld at_end=%d\n", n[0], n[1], (long)r3.size(), (int)(r3.begin() == n.end()));

  // 4) projection
  std::vector<S> s{{1}, {2}, {1}, {3}};
  auto r4 = std::ranges::remove(s, 1, &S::key);
  auto r5 = std::ranges::remove_if(s, [](int k) { return k == 3; }, &S::key);
  std::printf("proj size=%ld,%ld keep=%d,%d\n", (long)r4.size(), (long)r5.size(), s[0].key, s[1].key);

  // 5) empty range
  std::vector<int> e;
  auto r6 = std::ranges::remove(e, 1);
  std::printf("empty size=%ld\n", (long)r6.size());
  return 0;
}
