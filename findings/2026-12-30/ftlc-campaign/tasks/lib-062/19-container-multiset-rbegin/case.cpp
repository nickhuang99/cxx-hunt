#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.end(); --it;
  auto rit = s.rend(); --rit;
  std::cout << *it << *rit << "\n";
  return (*it == 3 && *rit == 1) ? 0 : 1;
}
