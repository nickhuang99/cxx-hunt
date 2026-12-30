#include <ranges>
#include <map>
#include <vector>
#include <string>
#include <utility>
#include <iostream>
// views::values / values_view (C++20 elements_view, C++23 members in the page): pair-like
// projection, reference/value types, mutability, const view, keys complement.
int main() {
  std::map<int, std::string> m{{1, "a"}, {2, "b"}, {3, "c"}};
  auto vals = m | std::views::values;
  static_assert(std::ranges::sized_range<decltype(vals)>);
  static_assert(std::same_as<std::ranges::range_reference_t<decltype(vals)>, std::string&>);
  static_assert(std::same_as<std::ranges::range_value_t<decltype(vals)>, std::string>);
  for (auto& s : vals) { s += '!'; std::cout << s; }
  std::cout << ' ' << *std::next(vals.begin()) << " sz=" << vals.size() << '\n';
  // constant view: reference is const string&
  const auto& cm = m;
  auto cvals = cm | std::views::values;
  static_assert(std::same_as<std::ranges::range_reference_t<decltype(cvals)>, const std::string&>);
  std::cout << *cvals.begin() << '\n';
  // views::values on vector<pair<int,double>> and views::keys complement
  std::vector<std::pair<int, double>> vp{{1, 1.5}, {2, 2.5}};
  auto vv = vp | std::views::values;
  double sum = 0; for (double d : vv) sum += d;
  std::cout << "sum=" << sum << " keys0=" << *(vp | std::views::keys).begin() << '\n';
  // values_view name (only well-formed for view<map>? no: values_view is elements_view<views::all_t<V>,1>)
  auto all = std::views::all(m);
  std::ranges::values_view<decltype(all)> named{all};
  std::cout << "named=" << *named.begin() << " n=" << named.size() << '\n';
  // empty map
  std::map<int, int> em;
  std::cout << "empty=" << (em | std::views::values).empty() << '\n';
}
