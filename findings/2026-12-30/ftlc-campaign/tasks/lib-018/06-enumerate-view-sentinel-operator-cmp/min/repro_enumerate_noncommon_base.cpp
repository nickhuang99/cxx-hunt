// min: enumerate_view over a non-common forward base -> must NOT model common_range (known #1367)
#include <ranges>
#include <cstdio>
#include <cstddef>
#include <type_traits>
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
  int xs[4]{1, 2, 3, 4};
  Fwd r{xs, xs + 4};
  auto e = std::views::enumerate(r);
  using S = std::ranges::sentinel_t<decltype(e)>;
  using I = std::ranges::iterator_t<decltype(e)>;
  std::printf("distinct=%d common=%d\n", (int)!std::same_as<S, I>,
              (int)std::ranges::common_range<decltype(e)>);
}
