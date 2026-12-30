#include <iterator>
#include <vector>
#include <iostream>
#include <compare>
int main(){
  std::vector<int> v{1, 2, 3};
  std::move_iterator<std::vector<int>::iterator> a(v.begin()), b(v.begin()), e(v.end());
  std::cout << std::boolalpha;
  // C++20: operator== (and <=> replacing < <= > >=)
  std::cout << "eq=" << (a == b) << (a == e) << "|";
  std::cout << "ord=" << ((a < e) ? 1 : 0) << ((a > e) ? 1 : 0) << ((e > a) ? 1 : 0) << ((a <= b) ? 1 : 0) << "|";
  std::cout << "sp_cmp=" << ((a <=> b) == 0) << ((a <=> e) < 0) << ((e <=> a) > 0) << "|";
  static_assert(std::is_same_v<decltype(a <=> e), std::strong_ordering>);
  // boundary: base() comparison must be used, not the pointed-to values
  std::cout << "self=" << (a == a) << "|";
  std::vector<int> w{3, 2, 1};
  std::move_iterator<std::vector<int>::iterator> wa(w.begin()), wb(w.begin() + 1);
  std::cout << "base=" << (wa < wb) << (wb < wa) << "|";
  std::cout << "\n";
}
