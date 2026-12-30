#include <iterator>
#include <vector>
#include <iostream>
#include <list>
int main(){
  std::vector<int> v{1, 2, 3, 4};
  using MI = std::move_iterator<std::vector<int>::iterator>;
  MI b(v.begin()), e(v.end());
  std::move_sentinel<std::vector<int>::iterator> s(v.end());
  // C++20: operator-(move_iterator, move_sentinel) and reversed
  std::cout << "fwd=" << (e - s) << "," << (b - s) << "|";
  std::cout << "rev=" << (s - e) << "," << (s - b) << "|";
  std::cout << "mid=" << (MI(v.begin() + 2) - s) << "|";
  std::cout << std::boolalpha;
  std::cout << "type=" << 1 << "|";
  // boundary: move_iterator - move_iterator still works (from the base iterator difference)
  std::cout << "mm=" << (e - b) << "|";
  // boundary: sized_sentinel_for holds for random access
  static_assert(std::sized_sentinel_for<std::move_sentinel<std::vector<int>::iterator>, MI>);
  std::cout << "sized=1|";
  std::cout << "\n";
}
