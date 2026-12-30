#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto r = s.rend(); --r;
  std::cout << *r << "\n";
  return *r == 1 ? 0 : 1;
}
