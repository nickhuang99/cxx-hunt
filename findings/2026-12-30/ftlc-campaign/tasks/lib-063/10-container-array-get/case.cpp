#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.end();
  std::cout << (*--it) << "\n";
  return *it == 3 ? 0 : 1;
}
