// Constrained algorithms and algorithms on ranges (P0896R4 <algorithm>/<ranges>) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <string>
#include <concepts>
#include <iostream>
#include <type_traits>
struct Pt { int x; int y; };
static_assert(std::ranges::input_range<std::vector<int>>);
static_assert(std::ranges::random_access_range<std::vector<int>>);
static_assert(std::ranges::sized_range<std::vector<int>>);
static_assert(std::ranges::view<std::ranges::subrange<int*>>);
int main() {
  // 1) dangling protection: algorithm on rvalue container yields dangling
  auto it = std::ranges::find(std::vector<int>{1, 2, 3}, 2);
  static_assert(std::same_as<decltype(it), std::ranges::dangling>);
  // 2) borrowed_range keeps iterator
  std::vector<int> v{5, 3, 1, 4};
  auto it2 = std::ranges::find(v, 4);
  static_assert(std::same_as<decltype(it2), std::vector<int>::iterator>);
  std::cout << "dangling=1 idx=" << (it2 - v.begin()) << "\n";
  // 3) constrained sort with projection + comparator
  std::vector<Pt> p{{2, 1}, {1, 9}, {2, 5}};
  std::ranges::sort(p, [](const Pt& a, const Pt& b) { return a.y > b.y; });
  std::cout << "sort1=" << p[0].y << "," << p[1].y << "," << p[2].y << "\n";
  // 4) views piped into a constrained algorithm
  auto r = v | std::views::filter([](int x) { return x % 2; }) | std::views::transform([](int x) { return x * 10; });
  std::vector<int> out;
  std::ranges::copy(r, std::back_inserter(out));
  std::cout << "pipe="; for (int x : out) std::cout << x << ","; std::cout << "\n";
  // 5) edge: empty range
  std::vector<int> e;
  auto r2 = std::ranges::minmax_element(e);
  std::cout << "empty=" << (r2.min == e.end() && r2.max == e.end()) << "\n";
  // 6) execution policy overload of ranges algorithms does not exist in C++20 (unconstrained only); check range-based overload tuple return
  auto [in, outi] = std::ranges::copy(v, out.begin());
  std::cout << "ret=" << *(in - 1) << " " << outi - out.begin() << "\n";
}
