#include <ranges>
#include <vector>
#include <cstdio>
#include <cstddef>

// range with distinct iterator / sentinel types (end path exercises sentinel_for)
struct Counted {
  const int* p;
  int n;
  struct Sentinel { const int* p; int n; };
  struct Iter {
    const int* p;
    using value_type = int;
    using difference_type = std::ptrdiff_t;
    int operator*() const { return *p; }
    Iter& operator++() { ++p; return *this; }
    Iter operator++(int) { Iter t = *this; ++p; return t; }
    bool operator==(const Iter& o) const { return p == o.p; }
  };
  Iter begin() const { return {p}; }
  Sentinel end() const { return {p + n, n}; }
};
inline bool operator==(Counted::Iter a, Counted::Sentinel b) { return a.p == b.p; }
inline bool operator==(Counted::Sentinel a, Counted::Iter b) { return a.p == b.p; }

int main() {
  int a[3] = {10, 20, 30};
  std::vector<int> v{1, 2};
  auto e1 = std::ranges::end(a);
  auto e2 = std::ranges::end(v);
  int cd[3] = {4, 5, 6};
  Counted c{cd, 3};
  auto ce = std::ranges::end(c);
  int n = 0;
  for (auto it = std::ranges::begin(c); it != ce; ++it) n += *it;
  std::printf("%ld %d %d %d\n",
              (long)(e1 - a), (e2 == v.end()), n,
              std::is_same_v<decltype(std::ranges::end(c)), Counted::Sentinel>);
  return 0;
}
