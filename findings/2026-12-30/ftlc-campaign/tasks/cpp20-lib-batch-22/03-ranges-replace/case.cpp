// ranges::replace / ranges::replace_if (C++20, [alg.replace] / P0896R4)
// why: C++20 range overloads accept a projection that is used to COMPARE (the
//      new value is assigned to the element *it, not to the projection).
#include <algorithm>
#include <cstdio>
#include <vector>

struct S { int key; };

int main() {
  std::vector<int> v{1, 3, 5, 3, 7};

  // 1) replace all occurrences of 3
  auto e1 = std::ranges::replace(v, 3, 30);
  std::printf("replace end=%d v=%d,%d,%d,%d,%d\n", (int)(e1 == v.end()),
              v[0], v[1], v[2], v[3], v[4]);

  // 2) replace_if with predicate
  std::ranges::replace_if(v, [](int x) { return x > 10; }, -1);
  std::printf("replace_if=%d,%d,%d,%d,%d\n", v[0], v[1], v[2], v[3], v[4]);

  // 3) value not present -> untouched
  std::vector<int> w{4, 5, 6};
  auto e3 = std::ranges::replace(w, 99, 1);
  std::printf("absent=%d,%d,%d end=%d\n", w[0], w[1], w[2], (int)(e3 == w.end()));

  // 4) projection is applied when comparing against old_value
  std::vector<int> q{3, -4, 3};
  std::ranges::replace(q, -3, 99, [](int x) { return -x; });
  std::printf("proj_cmp=%d,%d,%d\n", q[0], q[1], q[2]);

  // 5) replace_if with projection receives proj(*it), assigns new_value to *it
  std::vector<S> s{{1}, {2}, {1}};
  std::ranges::replace_if(s, [](int k) { return k == 1; }, S{7}, &S::key);
  std::printf("proj_if=%d,%d,%d\n", s[0].key, s[1].key, s[2].key);

  // 6) iterator pair form
  std::vector<int> z{1, 2, 1};
  auto e6 = std::ranges::replace(z.begin(), z.end(), 1, 4);
  std::printf("iter=%d,%d,%d end=%d\n", z[0], z[1], z[2], (int)(e6 == z.end()));

  // 7) empty
  std::vector<int> e;
  std::ranges::replace(e, 1, 2);
  std::printf("empty=%d\n", (int)(e.begin() == e.end()));
  return 0;
}
