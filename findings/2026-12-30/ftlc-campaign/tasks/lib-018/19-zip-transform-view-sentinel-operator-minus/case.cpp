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
  int xs[3]{7, 8, 9};
  BidiNC nb{xs, xs + 3};
  auto t = std::views::zip_transform([](int x, int y) { return x + y; }, a, nb);
  using S = std::ranges::sentinel_t<decltype(t)>;
  using I = std::ranges::iterator_t<decltype(t)>;
  std::printf("distinct=%d sized=%d\n", (int)!std::same_as<S, I>, (int)std::ranges::sized_range<decltype(t)>);
  auto it = t.begin();
  auto se = t.end();
  std::printf("it-se=%ld se-it=%ld\n", (long)(it - se), (long)(se - it));
  ++it;
  std::printf("after++ it-se=%ld se-it=%ld\n", (long)(it - se), (long)(se - it));
  std::printf("byref=%ld\n", (long)(t.begin() - se));
}
