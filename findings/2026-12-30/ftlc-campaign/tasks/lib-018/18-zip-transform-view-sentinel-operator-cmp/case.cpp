#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

#include <cstddef>
struct BidiNC {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    using iterator_concept = std::bidirectional_iterator_tag;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    It& operator--() { --p; return *this; }
    It operator--(int) { It t = *this; --p; return t; }
    bool operator==(const It& o) const { return p == o.p; }
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  friend std::ptrdiff_t operator-(const Se& s, const It& i) { return s.e - i.p; }
  friend std::ptrdiff_t operator-(const It& i, const Se& s) { return i.p - s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
  std::ptrdiff_t size() const { return e - b; }
};
int main() {
  std::vector<int> a{1, 2, 3, 4};
  std::list<char> l{'w', 'x', 'y'};
  auto t = std::views::zip_transform([](int x, char c) { return x * 10 + (c - 'w'); }, a, l);
  using S = std::ranges::sentinel_t<decltype(t)>;
  using I = std::ranges::iterator_t<decltype(t)>;
  std::printf("distinct=%d\n", (int)!std::same_as<S, I>);
  auto it = t.begin();
  auto se = t.end();
  int n = 0;
  for (; it != se; ++it) ++n;
  std::printf("n=%d at_end=%d\n", n, (int)(it == se));
  std::printf("begin_eq_end=%d ne_end=%d\n", (int)(t.begin() == se), (int)(t.begin() != se));
  auto f1 = a | std::views::filter([](int x) { return x > 1; });
  auto f2 = a | std::views::filter([](int x) { return x < 4; });
  auto tf = std::views::zip_transform([](int x, int y) { return x + y; }, f1, f2);
  int fn = 0;
  for (auto i = tf.begin(); i != tf.end(); ++i) ++fn;
  std::printf("filter n=%d eq_end=%d\n", fn, (int)(tf.begin() == tf.end()));
  int xs[3]{7, 8, 9};
  BidiNC nb{xs, xs + 3};
  auto t2 = std::views::zip_transform([](int x, int y) { return x + y; }, a, nb);
  auto i2 = t2.begin();
  std::printf("nc eq_end=%d ne=%d\n", (int)(i2 == t2.end()), (int)(i2 != t2.end()));
  int cn = 0;
  for (auto i = t2.begin(); i != t2.end(); ++i) ++cn;
  std::printf("nc n=%d eq_end=%d\n", cn, (int)(i2 == t2.end()));
}
