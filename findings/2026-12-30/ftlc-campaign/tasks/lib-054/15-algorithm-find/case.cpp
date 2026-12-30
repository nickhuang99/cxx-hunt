#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{3, 1, 2};
  auto it = std::find(v.begin(), v.end(), 2);
  bool nf = std::find(v.begin(), v.end(), 9) == v.end();
  std::cout << (it - v.begin()) << " " << nf << "\n";
  return ((it - v.begin()) == 2 && nf) ? 0 : 1;
}
