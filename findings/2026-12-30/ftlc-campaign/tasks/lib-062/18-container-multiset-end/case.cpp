#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{3, 1, 3};
  int first = *s.begin(), last = *s.rbegin();
  std::cout << first << last << " " << (s.begin() != s.end()) << "\n";
  return (first == 1 && last == 3) ? 0 : 1;
}
