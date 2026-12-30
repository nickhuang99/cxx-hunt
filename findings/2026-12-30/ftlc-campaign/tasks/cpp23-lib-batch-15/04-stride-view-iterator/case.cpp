#include <ranges>
#include <vector>
#include <string>
#include <iterator>
#include <iostream>
// stride_view::iterator: base(), *, ++/--, +=, -=, +, -, comparisons, [] (random access base),
// iter_move / iter_swap.
int main() {
  std::vector<int> v{1, 2, 3, 4, 5, 6, 7, 8, 9};
  auto s = v | std::views::stride(2);  // elements 1,3,5,7,9
  auto it = s.begin();
  std::cout << *it << " base_off=" << (&*it.base() - v.data()) << '\n';
  ++it;                                // 3, base index 2
  std::cout << *it << " base_off=" << (&*it.base() - v.data()) << '\n';
  auto it2 = it + 2;                   // 7
  std::cout << *it2 << " at1=" << it2[1] << " diff=" << (it2 - it) << " lt=" << (it < it2)
            << " ge=" << (it2 >= it) << " le=" << (it <= it2) << " gt=" << (it2 > it)
            << " eq=" << (it == s.begin() + 1) << '\n';
  it2 -= 1;                            // 5
  std::cout << *it2 << " rev=" << std::ranges::distance(s) << '\n';
  // iter_move: lvalue-stride element yields T&&
  static_assert(std::same_as<decltype(std::ranges::iter_move(s.begin())), int&&>);
  std::vector<std::string> vs{"aa", "bb", "cc", "dd"};
  auto ss = vs | std::views::stride(2);
  std::string m = std::ranges::iter_move(ss.begin());
  std::cout << "moved=" << m << " left=[" << vs[0] << "]\n";
  // iter_swap on stride iterator swaps the pointed-to elements
  std::vector<int> w{1, 2, 3, 4, 5};
  auto sw = w | std::views::stride(2);
  std::ranges::iter_swap(sw.begin(), sw.begin() + 1);
  std::cout << "swap:" << w[0] << ',' << w[2] << ',' << w[4] << '\n';
}
