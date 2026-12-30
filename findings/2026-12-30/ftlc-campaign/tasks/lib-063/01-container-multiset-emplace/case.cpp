#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.emplace(2);
  std::cout << s.size() << " " << *it << "\n";
  return (s.size() == 4 && *it == 2) ? 0 : 1;
}
