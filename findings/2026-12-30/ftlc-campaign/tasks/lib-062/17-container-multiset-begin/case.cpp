#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{3, 1, 3};
  std::cout << *s.begin() << *s.rbegin() << "\n";
  s.emplace(2);
  auto it = s.emplace(2);
  std::cout << s.size() << " " << *it << "\n";
  return (s.size() == 5 && *it == 2) ? 0 : 1;
}
