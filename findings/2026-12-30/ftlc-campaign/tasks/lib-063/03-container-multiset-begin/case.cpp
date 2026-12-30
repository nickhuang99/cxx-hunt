#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{3, 1, 2};
  int first = *s.begin();
  std::cout << first << " " << (s.begin() != s.end()) << "\n";
  return first == 1 ? 0 : 1;
}
