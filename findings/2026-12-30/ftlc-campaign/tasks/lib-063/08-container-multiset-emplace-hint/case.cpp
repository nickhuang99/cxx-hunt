#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.emplace_hint(s.end(), 4);
  std::cout << *it << " " << s.size() << "\n";
  return (*it == 4 && s.size() == 4) ? 0 : 1;
}
