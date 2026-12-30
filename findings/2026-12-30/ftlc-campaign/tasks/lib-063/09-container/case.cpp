#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  int v = *s.begin();
  std::cout << v << "\n";
  return v == 1 ? 0 : 1;
}
