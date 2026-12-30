#include <iterator>
#include <vector>
#include <iostream>
#include <string>
#include <type_traits>
int main(){
  std::vector<std::string> v{"abc"};
  std::move_iterator<std::vector<std::string>::iterator> mi(v.begin());
  std::cout << "deref=" << *mi << "|";
  // C++20: ranges::iter_move(move_iterator) must yield T&& (an rvalue reference)
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(mi)), std::string&&>);
  std::string s = std::ranges::iter_move(mi);
  std::cout << "moved=" << s << "," << v[0].size() << "|";
  // boundary: plain iterator keeps the reference value category
  std::vector<int> w{5};
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(w.begin())), int&&>);
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(std::declval<std::vector<int>&>().begin())), int&&>);
  std::cout << "rv=" << std::ranges::iter_move(w.begin()) << "|";
  // boundary: move_iterator over a const_iterator -> const T&&
  std::move_iterator<std::vector<int>::const_iterator> cmi(w.cbegin());
  static_assert(std::is_same_v<decltype(std::ranges::iter_move(cmi)), const int&&>);
  std::cout << "crv=1|";
  std::cout << "\n";
}
