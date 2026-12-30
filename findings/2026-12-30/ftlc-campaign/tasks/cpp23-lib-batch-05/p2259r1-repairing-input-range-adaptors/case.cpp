// P2259R1: repair input range adaptors + counted_iterator (views::take over a pure input range, views::counted)
#include <ranges>
#include <iterator>
#include <cstdio>
struct InputIt {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int* p = nullptr;
  int operator*() const { return *p; }
  InputIt& operator++() { ++p; return *this; }
  void operator++(int) { ++p; }
  bool operator==(const InputIt&) const = default;
};
static_assert(std::input_iterator<InputIt>);
static_assert(!std::forward_iterator<InputIt>);
struct Range { int* b; int* e; InputIt begin() const { return InputIt{b}; } InputIt end() const { return InputIt{e}; } };
int main(){
  int a[5] = {1,2,3,4,5};
  Range r{a, a+5};
  static_assert(std::ranges::input_range<Range>);
  auto t = std::views::take(r, 3);
  int s = 0; for (int x : t) s += x;
  auto c = std::views::counted(InputIt{a}, 2);
  int k = 0; for (int x : c) { ++k; (void)x; }
  printf("s=%d k=%d\n", s, k);
}
