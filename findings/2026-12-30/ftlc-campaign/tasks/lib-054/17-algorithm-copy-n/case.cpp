#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{4, 5, 6}, b(5, -1);
  auto it = std::copy_n(a.begin(), 2, b.begin() + 2);
  std::cout << (it - b.begin()) << " " << b[2] << b[3] << b[4] << "\n";
  return ((it - b.begin()) == 4 && b[3] == 5 && b[4] == -1) ? 0 : 1;
}
