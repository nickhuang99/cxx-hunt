#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{1, 2, 3}, b{3, 1, 2}, c{1, 2, 4};
  bool ab = std::is_permutation(a.begin(), a.end(), b.begin());
  bool ac = std::is_permutation(a.begin(), a.end(), c.begin());
  std::cout << ab << ac << "\n";
  return (ab && !ac) ? 0 : 1;
}
