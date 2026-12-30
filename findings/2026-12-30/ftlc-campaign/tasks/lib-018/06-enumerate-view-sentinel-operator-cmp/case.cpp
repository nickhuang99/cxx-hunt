#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

#include <cstddef>
struct Fwd {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    bool operator==(const It& o) const { return p == o.p; }
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
};
int main() {
  int xs[4]{10, 20, 30, 40};
  Fwd r{xs, xs + 4};
  auto e = std::views::enumerate(r);
  using S = std::ranges::sentinel_t<decltype(e)>;
  using I = std::ranges::iterator_t<decltype(e)>;
  static_assert(std::sentinel_for<S, I>);
  std::printf("distinct=%d common=%d ", (int)!std::same_as<S, I>, (int)std::ranges::common_range<decltype(e)>);
  auto it = e.begin();
  S se = e.end();
  std::printf("begin_eq=%d ne=%d eq_back=%d\n", (int)(it == se), (int)(it != se), (int)(se == it));
  while (!(it == se)) ++it;
  std::printf("at_end=%d\n", (int)(it == se));
}
