#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto r = s.rbegin();
  std::cout << *r << " " << (r != s.rend()) << "\n";
  return *r == 3 ? 0 : 1;
}
