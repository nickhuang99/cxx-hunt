#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.emplace_hint(s.begin(), 1);
  std::cout << s.size() << " " << *it << "\n";
  return (s.size() == 4 && *it == 1) ? 0 : 1;
}
