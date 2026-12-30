#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{1, 2, 3}, b(5, 0);
  auto it = std::copy(a.begin(), a.end(), b.begin() + 1);
  std::cout << (it - b.begin()) << " " << b[1] << b[3] << b[4] << "\n";
  return ((it - b.begin()) == 4 && b[3] == 3 && b[4] == 0) ? 0 : 1;
}
