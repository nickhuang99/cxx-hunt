#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{1, 2, 3}, b{1, 3};
  bool s = std::is_sorted(a.begin(), a.end());
  bool ns = std::is_sorted(b.begin(), b.end());
  std::cout << s << ns << "\n";
  return (s && !ns) ? 0 : 1;
}
