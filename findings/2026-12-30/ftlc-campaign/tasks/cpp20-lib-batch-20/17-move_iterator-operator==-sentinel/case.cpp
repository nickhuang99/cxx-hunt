#include <iterator>
#include <vector>
#include <iostream>
int main(){
  std::vector<int> v{1, 2, 3};
  using MI = std::move_iterator<std::vector<int>::iterator>;
  MI b(v.begin()), e(v.end());
  std::move_sentinel<std::vector<int>::iterator> s(v.end());
  std::cout << std::boolalpha;
  // C++20: operator==(move_iterator, move_sentinel) and reversed
  std::cout << "fwd=" << (b == s) << (e == s) << "|";
  std::cout << "rev=" << (s == b) << (s == e) << "|";
  // operator!= must be rewritten from == (C++20)
  std::cout << "ne=" << (b != s) << (e != s) << "|";
  // boundary: iterating a range with move_sentinel
  int n = 0;
  for (MI it(v.begin()); it != s; ++it) { n += *it; }
  std::cout << "sum=" << n << "|";
  // boundary: different sentinel (const_iterator) -> heterogeneous equality
  std::move_sentinel<std::vector<int>::const_iterator> cs(v.cend());
  std::cout << "het=" << (e == cs) << (b == cs) << "|";
  std::cout << "\n";
}
