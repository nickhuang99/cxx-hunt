#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto r = s.rbegin();
  int v = *r;
  ++r;
  int w = *r;
  std::cout << v << w << (s.rbegin() != s.rend()) << "\n";
  return (v == 3 && w == 2) ? 0 : 1;
}
