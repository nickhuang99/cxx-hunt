#include <ranges>
#include <vector>
#include <string>
#include <iterator>
#include <iostream>
// enumerate_view::iterator (C++23): base(), index(), *, [], ++/--, +=, +, -, ==, <=>, iter_move.
int main() {
  std::vector<std::string> v{"aa", "bb", "cc", "dd", "ee"};
  auto e = std::views::enumerate(v);
  for (auto [i, s] : e) std::cout << i << ':' << s << ' ';
  std::cout << '\n';
  auto it = e.begin();
  std::cout << "idx=" << it.index() << " baseoff=" << (&*it.base() - v.data()) << '\n';
  ++it;
  auto it3 = it + 2;
  std::cout << "i=" << it3.index() << " at=" << std::get<0>(it3[1]) << "/" << std::get<1>(it3[1])
            << " diff=" << (it3 - it) << " lt=" << (it < it3) << " gt=" << (it3 > it)
            << " eq=" << (it == e.begin() + 1) << '\n';
  it3 -= 2;
  std::cout << it3.index() << ' ' << std::get<1>(*it3) << '\n';
  --it3;
  std::cout << it3.index() << ' ' << std::get<0>(*it3) << ' ' << std::get<1>(*it3) << '\n';
  // iter_move returns tuple<difference_type, range_rvalue_reference_t<Base>> and moves the value
  auto moved = std::ranges::iter_move(e.begin());
  std::cout << "moved=" << std::get<0>(moved) << "/" << std::get<1>(moved) << " left=[" << v[0]
            << "]\n";
  // const iterate: index is long, element is const-qualified base value
  const auto& cw = v;
  auto cew = std::views::enumerate(cw);
  auto [k, x] = *cew.begin();
  std::cout << k << ':' << x << '\n';
}
