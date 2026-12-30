#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{3, 1, 2};
  auto it = s.end(); --it;
  int v = *it;
  int n = 0; for (auto x = s.begin(); x != s.end(); ++x) n++;
  std::cout << v << " " << n << "\n";
  return (v == 3 && n == 3) ? 0 : 1;
}
