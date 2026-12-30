// ranges::generate (C++20, [alg.generate] / P0896R4)
// why: range-taking generate assigns gen() to each element and returns the end
//      iterator; the generator is copied inside the call so state does not leak.
#include <algorithm>
#include <array>
#include <cstdio>
#include <vector>

int main() {
  // 1) stateful lambda
  std::vector<int> v(4, 0);
  int state = 0;
  auto e1 = std::ranges::generate(v, [&state]() { return ++state * 2; });
  std::printf("gen=%d,%d,%d,%d end=%d outer=%d\n",
              v[0], v[1], v[2], v[3], (int)(e1 == v.end()), state);

  // 2) generator by value: internal copy mutated, original untouched
  int called = 0;
  std::array<int, 3> a{{0, 0, 0}};
  auto g = [called]() mutable { return ++called * 10; };
  std::ranges::generate(a, g);
  std::printf("arr=%d,%d,%d orig=%d\n", a[0], a[1], a[2], called);

  // 3) empty range: generator never invoked
  int n = 0;
  std::vector<int> e;
  std::ranges::generate(e, [&n]() { return ++n; });
  std::printf("empty=%d called=%d\n", (int)e.empty(), n);

  // 4) generated sequence is a prefix of ints
  std::vector<int> s(5, 0);
  int i = 0;
  std::ranges::generate(s, [&i]() { return i++; });
  std::printf("seq=%d,%d,%d,%d,%d\n", s[0], s[1], s[2], s[3], s[4]);
  return 0;
}
