#include <ranges>
#include <forward_list>
#include <iostream>
#include "../noncommon_range.h"
// slide_view::sentinel (C++23): operator==(sentinel, iterator) ADL-only, != synthesized.
// A forward non-common, non-sized base (FwdRange) makes slide_view's end() a sentinel and
// common_range false (cppreference slide_view/end: end() returns iterator only when the base
// is sized/common; slide_view::sentinel exists for that case).
int main() {
  std::cout << "base common=" << std::ranges::common_range<FwdRange>
            << " sized=" << std::ranges::sized_range<FwdRange> << ' ';
  int xs[6]{1, 2, 3, 4, 5, 6};
  FwdRange r{xs, xs + 6};
  auto s = r | std::views::slide(2);
  std::cout << "slide_common=" << std::ranges::common_range<decltype(s)> << ' ';
  auto it = s.begin();
  auto se = s.end();
  int n = 0;
  for (; it != se; ++it) {
    auto w = *it;
    std::cout << *w.begin() << ';';
    ++n;
  }
  std::cout << " n=" << n << " end_eq=" << (it == se) << ' ' << (se == it) << '\n';
  // iterating via a for loop like cppreference slide/end example
  for (const auto sub : s) {
    std::cout << '[';
    for (auto b = sub.begin(); b != sub.end(); ++b) std::cout << *b;
    std::cout << ']';
  }
  std::cout << '\n';
}
